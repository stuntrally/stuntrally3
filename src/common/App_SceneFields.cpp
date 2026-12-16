#include "pch.h"
#include "RenderConst.h"
#include "Def_Str.h"
#include "paths.h"
#include "settings.h"
#include "App.h"
#ifdef SR_EDITOR
	#include "CGui.h"
	#include "Road.h"
#else
	#include "game.h"
#endif

#include "SceneXml.h"
#include "CScene.h"
#include "CData.h"
#include "FluidsXml.h"
#include "PresetsXml.h"
#include "SceneClasses.h"

#include "Axes.h"
#include "BtOgreGP.h"
#include "ShapeData.h"
#include <BulletCollision/CollisionDispatch/btCollisionObject.h>
#include <BulletCollision/CollisionShapes/btCollisionShape.h>
#include <BulletCollision/CollisionShapes/btBoxShape.h>
#include <BulletCollision/CollisionShapes/btSphereShape.h>
#include <LinearMath/btSerializer.h>

#include <OgreCommon.h>
#include <OgreItem.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreCamera.h>
using namespace Ogre;
using namespace std;



///  🆕🎆 Create Fields
//-------------------------------------------------------------------------------------------------------
void App::CreateFields()
{
	for (int i=0; i < scn->sc->fields.size(); ++i)
		CreateField(i);
}

void App::CreateField(int i)
{
	SField& f = scn->sc->fields[i];
	// String s = toStr(i);  // counter for names
	/*const PCollect* col = scn->data->pre->GetCollect(c.name);
	if (!col)
	{
		LogO(String("Collect not in presets name: ") + c.name);
		col = scn->data->pre->GetCollect("gem1b");  // use default 1st
	}*/

	//  add to ogre 🟢
#ifndef SR_EDITOR  // game,  ed always shows
	bool rev = pSet->game.track_reversed;
	bool dir = f.trackDir == FD_Both ||  // both
				f.trackDir == FD_Normal && !rev || f.trackDir == FD_Reverse && rev;  // 1 dir only
	if (f.vis && dir)
	{
#endif
		try 
		{	f.it = mSceneMgr->createItem(
				f.shape == FS_Sphere ? "sphere1k.mesh" // "sphere.mesh"
				: "cube.mesh");  //-
			f.it->setDatablockOrMaterialName(
				f.type == FT_Accel ? "checkpoint_lap" :  // cyan
				f.type == FT_Gravity ? "checkpoint_lastlap" :  // yellow
				f.type == FT_Teleport ? "checkpoint_finish" :  // red
					"checkpoint_normal"  // green
			);
			f.it->setCastShadows(0);
		}
		catch (Exception& e)
		{
			LogO(String("Create field fail: ") + e.what());
			return;
		}
		f.it->setRenderQueueGroup( RQG_AlphaVegObj );

		//  pos, scale  ----
		f.nd = mSceneMgr->getRootSceneNode(SCENE_DYNAMIC)->createChildSceneNode();
		f.nd->setPosition(f.pos);
		f.UpdScale();
		f.nd->attachObject(f.it);  f.it->setVisibilityFlags(RV_Objects);  //?

		//  particles
		f.ps = mSceneMgr->createParticleSystem(
			f.type == FT_Accel ? "FieldAccel" :  // cyan
			f.type == FT_Gravity ? "FieldGravity" :  // yellow
			f.type == FT_Teleport ? "FieldTeleport" :  // red
				"FieldDamp"  // green
		);  // todo par?
		f.ps->setVisibilityFlags(RV_Particles);

		f.UpdEmitter();
		f.ps->getEmitter(0)->setEmissionRate(200);  // todo par ..

		f.nd->attachObject(f.ps);
		f.nd->_getFullTransformUpdated();  //?
#ifndef SR_EDITOR  // game
	}
#endif
#ifdef SR_EDITOR  // ed hide
	// bool vis = edMode == ED_Fields && !bMoveCam && f.vis;
	bool vis = f.vis;
	f.nd->setVisible(vis);  //?
#endif


	//  add to bullet world  (in game)
#ifndef SR_EDITOR
	if (dir)
	{
		///  🏢 static  . . . . . . . . . . . . 
		btCollisionShape* bshp = 0;
		if (f.shape == FS_Sphere)
			bshp = new btSphereShape(f.size.x * 0.5f);
		else
			bshp = new btBoxShape(btVector3(f.size.x,f.size.z,f.size.y) * 0.5f);

		size_t id = SU_Collect + i;
		bshp->setUserPointer((void*)id);
		bshp->setMargin(0.1f); //

		btCollisionObject* bco = new btCollisionObject();
		btTransform tr;  tr.setIdentity();  tr.setOrigin(btVector3(f.pos.x,-f.pos.z,f.pos.y));
		bco->setActivationState(DISABLE_SIMULATION);
		bco->setCollisionShape(bshp);	bco->setWorldTransform(tr);

		bco->setCollisionFlags(bco->getCollisionFlags() |
			btCollisionObject::CF_STATIC_OBJECT | btCollisionObject::CF_NO_CONTACT_RESPONSE);

		bco->setUserPointer(new ShapeData(ST_Field, 0, 0, 0, 0, &f));  /// *
		pGame->collision.world->addCollisionObject(bco);
		// pGame->collision.shapes.push_back(bshp);  //?
		f.co = bco;
	}
#endif
}


///  💥🎆 Destroy
//-------------------------------------------------------------------------------------------------------
void App::DestroyFields(bool clear)
{
	for (int i=0; i < scn->sc->fields.size(); ++i)
		DestroyField(i);

	if (clear)
		scn->sc->fields.clear();
}

void App::DestroyField(int i)
{
	SField& f = scn->sc->fields[i];
	//  ogre
	if (f.ps)  mSceneMgr->destroyParticleSystem(f.ps);  f.ps = 0;
	if (f.nd)  mSceneMgr->destroySceneNode(f.nd);  f.nd = 0;
	if (f.it)  mSceneMgr->destroyItem(f.it);  f.it = 0;

	//  bullet
	if (f.co)
	{	delete f.co->getCollisionShape();
		#ifdef SR_EDITOR
		world->removeCollisionObject(f.co);
		#else
		pGame->collision.world->removeCollisionObject(f.co);
		#endif
		delete f.co;  f.co = 0;
	}
}


//  👆 Pick
//-------------------------------------------------------------------------------------------------------
#ifdef SR_EDITOR
void App::PickFields()
{
	const auto& flds = scn->sc->fields;
	bool vis = edMode == ED_Fields && !flds.empty() && !bMoveCam;
	if (!vis)  return;

	// iFldCur = -1;
	Vector3 cam, dir;  Ray ray;  GetCam(cam, dir, ray);

	Real distMin = FLT_MAX;
	int ie = -1;
	for (int i=0; i < flds.size(); ++i)
	{
		Real dist = GetDist(cam, dir, flds[i].nd->getPosition());
		if (dist < distMin)
		{	distMin = dist;  ie = i;
	}	}
	
	if (ie != -1)
		iFldCur = ie;
}

void App::UpdFldPick()
{
	int flds = scn->sc->fields.size();
	bool bFields = edMode == ED_Fields && !bMoveCam && flds > 0;
	if (flds > 0)
		iFldCur = std::min(iFldCur, flds-1);

	if (!boxField.nd)  return;
	boxField.nd->setVisible(bFields);
	if (!bFields)  return;
	
	const SField& f = scn->sc->fields[iFldCur];
	const Aabb& ab = f.nd->getAttachedObject(0)->getLocalAabb();
	Vector3 s = f.size * ab.getSize();  // * sel fld's node aabb

	boxField.nd->setPosition(f.pos);
	// boxFld.nd->setOrientation(rotO);
	boxField.nd->setScale(s);
	boxField.nd->_getFullTransformUpdated();

	UpdTelepEnd();
}


//  type add +-1
void App::SetFldType(int add)
{
	auto& fld = scn->sc->fields;
	bool out = iFldCur < 0 || iFldCur >= fld.size();
	auto& type = out ? fldNew.type : fld[iFldCur].type;

	int t = (type +FT_All +add) % FT_All;  // add
	if (!out)
		DestroyField(iFldCur);
	type = (FieldTypes)t;
	if (!out)
		CreateField(iFldCur);
}

void App::SetFldShape(int add)
{
	auto& fld = scn->sc->fields;
	bool out = iFldCur < 0 || iFldCur >= fld.size();
	auto& shp = out ? fldNew.shape : fld[iFldCur].shape;

	int sh = (shp +FS_All +add) % FS_All;  // add
	if (!out)
		DestroyField(iFldCur);
	shp = (FieldShapes)sh;
	if (!out)
		CreateField(iFldCur);
}

void App::TogFldVis()
{
	auto& fld = scn->sc->fields;
	bool out = iFldCur < 0 || iFldCur >= fld.size();
	bool& vis = out ? fldNew.vis : fld[iFldCur].vis;

	if (!out)
		DestroyField(iFldCur);
	vis = !vis;
	if (!out)
		CreateField(iFldCur);
}

void App::SetFldDir(int add)
{
	auto& fld = scn->sc->fields;
	bool out = iFldCur < 0 || iFldCur >= fld.size();
	auto& dir = out ? fldNew.trackDir : fld[iFldCur].trackDir;

	int d = (dir +FD_All +add) % FD_All;  // add
	dir = (FieldTrkDir)d;
}

void App::TogTlpSetDir()
{
	auto& fld = scn->sc->fields;
	bool out = iFldCur < 0 || iFldCur >= fld.size();
	auto& td = out ? fldNew.tlpSetDir : fld[iFldCur].tlpSetDir;
	// if = teleport..
	td = !td;
}


///  🆕 add new field
void App::AddNewFld()
{
	SField f = fldNew;

	const Vector3& v = scn->road->posHit;
	f.pos = v;
	f.pos.y += fldNew.pos.y;

	auto& fld = scn->sc->fields;
	fld.push_back(f);
	CreateField(fld.size()-1);
}


//  preview model for insert
void App::SetFldNewType(int tnew)
{
	// iFldTNew = tnew;
	if (fldNew.nd)	{	mSceneMgr->destroySceneNode(fldNew.nd);  fldNew.nd = 0;  }
	if (fldNew.it)	{	mSceneMgr->destroyItem(fldNew.it);  fldNew.it = 0;  }
	
	try
	{
		fldNew.it = mSceneMgr->createItem(
				fldNew.shape == FS_Sphere ? "sphere1k.mesh" // "sphere.mesh"
				: "cube.mesh");  //-
		fldNew.nd = mSceneMgr->getRootSceneNode()->createChildSceneNode();
		fldNew.nd->attachObject(fldNew.it);  fldNew.it->setVisibilityFlags(RV_Vegetation);
		UpdFldNewNode();
	}
	catch (Exception ex)
	{
		LogO("no field! " + ex.getFullDescription());
	}
}

void App::UpdFldNewNode()
{
	if (!scn->road || !fldNew.nd)  return;

	bool vis = scn->road->bHitTer && bEdit() && iFldCur == -1 && edMode == ED_Fields;
	fldNew.nd->setVisible(vis);
	if (!vis)  return;
	
	Vector3 p = scn->road->posHit;  p.y += fldNew.pos[2];
	fldNew.nd->setPosition(p);
	fldNew.UpdScale();
	fldNew.nd->_getFullTransformUpdated();
}

void App::FldShowAll(bool show)
{
	for (const auto& f : scn->sc->fields)
		if (f.nd)
			f.nd->setVisible(show && f.vis);  // ||
}

//  set pos from obj
void CGui::btnFldObjSetPos(WP)
{
	auto& i = app->iFldCur;
	bool out = i < 0 || i >= scn->sc->fields.size();
	if (out)  return;
	auto& io = app->iObjCur;
	out = io < 0 || io >= scn->sc->objects.size();
	if (out)  return;

	auto& fld = scn->sc->fields[i];
	auto& obj = scn->sc->objects[io];
	fld.pos = obj.nd->getPosition();
	app->UpdFldPick();
}
#endif  // ed

void SField::UpdScale()
{
	if (!nd)  return;
	if (shape == FS_Sphere)
		nd->setScale(size.x * Vector3::UNIT_SCALE);
	else
		nd->setScale(size);
}
