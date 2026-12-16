#include "pch.h"
#include "Def_Str.h"
#include "Gui_Def.h"
#include "GuiCom.h"
#include "Road.h"
#include "paths.h"
#include "settings.h"

#include "SceneXml.h"
#include "TracksXml.h"
#include "CData.h"
#include "CScene.h"
#include "CGui.h"
#include "App.h"
#include "settings_com.h"
#ifndef SR_EDITOR
	#include "game.h"
	#include "CHud.h"
	// #include "SplitScreen.h"
#endif
#include "MultiList2.h"
#include <OgreRoot.h>
#include <OgreMaterialManager.h>
#include <OgreSceneManager.h>
// #include <OgreTerrain.h>
// #include <OgreWindow.h>
#include <MyGUI.h>
// #include "MyGUI_ScrollView.h"
//#include <MyGUI_Delegate.h>
//#include <MyGUI_Widget.h>
//#include <MyGUI_EditBox.h>
//#include <MyGUI_ImageBox.h>
//#include <MyGUI_Gui.h>
//#include <MyGUI_Window.h>
//#include <MyGUI_TabItem.h>
using namespace MyGUI;
using namespace Ogre;
using namespace std;


///  * * * *  CONST  * * * *
//-----------------------------------------------------------------------------------------------------------

//  🌈📐 track difficulties colors from value
const String CGuiCom::clrsVal[CGuiCom::iClrsVal] =  // ed val
	{"#0040FF", "#0080FF", "#30C0FF", "#00FFFF", "#00FF80", "#00FF00", "#60FF00", "#C0FF00", "#FFFF00",
	 "#FFD000", "#FF9000", "#FF5000", "#FF2080", "#FF40C0", "#FF80FF", "#FFA0C0", "#D0D0D0", "#B0B0FF", "#8080FF", "#C040FF", "#FF4040", "#FF1010" };
const String CGuiCom::clrsDiff[CGuiCom::iClrsDiff] =  // difficulty
	{"#60C0FF", "#00FF00", "#60FF00", "#C0FF00", "#FFFF00", "#FFC000", "#FF6000", "#FF4040", "#FF7090"};
const String CGuiCom::clrsRating[CGuiCom::iClrsRating] =  // rating
	{"#808080", "#606060", "#7090A0", "#60C8D8", "#A0D0F0", "#D0E0FF", "#FCFEFF"};
const String CGuiCom::clrsLong[CGuiCom::iClrsLong] =  // long
	{"#E0D0D0", "#E8C0C0", "#F0B0B0", "#F8A0A0", "#FF9090", "#FF8080", "#F07070", "#F06060", "#E04040", "#D03030", "#D01818"};
const String CGuiCom::clrsSum[CGuiCom::iClrsSum] =  // sum sigma
	{"#D0D0E0", "#C0C0E8", "#B0B0F0", "#A0A0F8", "#9090FF", "#8080F0", "#A070F0", "#A050FF", "#C080E0", "#C060C0"};

const String CGuiCom::getClrVal(int i)    {  return clrsVal   [std::min(iClrsVal   -1,i)];  }
const String CGuiCom::getClrDiff(int i)   {  return clrsDiff  [std::min(iClrsDiff  -1,i)];  }
const String CGuiCom::getClrRating(int i) {  return clrsRating[std::min(iClrsRating-1,i)];  }
const String CGuiCom::getClrLong(int i)   {  return clrsLong  [std::min(iClrsLong  -1,i)];  }
const String CGuiCom::getClrSum(int i)    {  return clrsSum   [std::min(iClrsSum   -1,i)];  }


//  column widths in MultiList2,  track detailed
const int wi = 15;            // id name nm  N3  scn ver !6  *7  o   c   w   ~   J   L   P   /   s   f:  E   l   u*  u+   |
const int CGuiCom::colTrk[35] = {40, 90, 80, 25, 76, 25, wi, wi, wi, wi, wi, wi, wi, wi, wi, wi, wi, wi, 22, 22, wi, wi, 24};
#ifndef SR_EDITOR
const int CGui::colCar[16] = {34, 80, 27, wi, wi, wi, wi, 37, 45, 24};  // car
//  column widths  games lists
const int CGui::colCh [16] = {4, 200, 120, 50, 80, 80, 60, 40};  // champs
const int CGui::colChL[16] = {4, 180, 90, 100, 50, 60, 60, 60, 50};  // challs
const int CGui::colSt [16] = {36, 170, 100, 90, 50, 80, 70};  // stages
const int CGui::colCol[16] = {4, 130, 80, 60, 40, 30, 50, 24};  // collect
#endif


//  util  get scenery color string from track name
String CGuiCom::GetSceneryColor(String name, String* sc)
{
	if (name.length() < 3)  return "#707070";

	int id = app->scn->data->tracks->trkmap[name];
	const TrackInfo* pTrk = id==0 ? 0 : &app->scn->data->tracks->trks[id-1];

	char ch = name.c_str()[0];  // vdr
	if (ch == 'T' && name.c_str()[1] == 'e')  // Test,TestC
		return (name.length() > 5 && name.c_str()[4] == 'C') ? "#A0C0D0" : "#A0A0A0";
	else
	if (pTrk)
	{	//if (sc)  *sc = pTrk->scenery;
		return scnClr[pTrk->scenery];
	}
	else  // user *
	{
		if (name.c_str()[0]=='*')
			name = name.substr(1);
		String ss;
		size_t p = name.find_first_of("-0123456789");
		if (p != string::npos)
			ss = name.substr(0, p);  //LogO(ss);
		else
			ss += name.c_str()[0];
		String s1 = scnN[ss];  if (sc)  *sc = s1;
		return scnClr[s1];
	}
	return "#707070";
}
//-----------------------------------------------------------------------------------------------------------


//  gallery image click
void CGuiCom::imgTrkGal(WP img)
{
	auto i = s2i(img->getUserString("i"));
	trkList->setIndexSelected(i);
	trkList->beginToItemAt(max(0, i-11));
	listTrackChng(trkList, i);
}

//  📃➕ Add tracks list item
void CGuiCom::AddTrkL(std::string name, int user,
	const TrackInfo* ti, const UserTrkInfo* ui)
{
	String sc, c = GetSceneryColor(name, &sc);
	Mli2 li = trkList;

	//  split -
	string pre, shrt;
	size_t p = name.find("-");  // Test
	if (p != string::npos /*&& !(name[0]=='T' && name[1]=='e')*/)
	{
		pre = name.substr(0,p);
		shrt = name.substr(p+1);  // short name
	}else
	{	pre = name;  shrt = name;  }


	//  gallery img  []  ----
	if (scvTracks)
	{
		int sx = 160, sm = sx + 16, yt = 26;  // par zoom..?
		Img img = scvTracks->createWidget<ImageBox>("ImageBox",
			xTrk, yTrk, sx, sx, Align::Left);
		img->setImageTexture(name+".jpg");  // _previews/
		img->eventMouseButtonClick += newDelegate(this, &CGuiCom::imgTrkGal);
		img->setUserString("i", toStr(trkList->getItemCount()));

		Txt txt = scvTracks->createWidget<TextBox>("TextBox",
			xTrk, yTrk + sx, sx, yt, Align::Left);
		txt->setCaption(c+ shrt);  txt->setTextShadow(1);
		txt->setFontName("font.small");
		
		// setOrigPos(img, "GameWnd");  //?
		/*if (pSet->tracks_view == TV_GalleryList)
			yTrk += sm + yt;
		else*/
		{	xTrk += sm;
			if (xTrk > 800)
			{	xTrk = 0;
				yTrk += sm + yt;
		}	}
		imgGal.push_back(img);
		txtGal.push_back(txt);
	}
	// scvTracks->setSc


	//  add  name = prefix-short
	li->addItem(c+ pre, 0);
	int l = li->getItemCount()-1;
	li->setSubItemNameAt(1,l, c+ name);
	li->setSubItemNameAt(2,l, c+ shrt);

	if (!ti)  //  user (or new) trks
	{	if (!sc.empty())
			li->setSubItemNameAt(4,l, c+ TR("#{SC_"+sc+"}"));
		return;
	}
	//  details
	li->setSubItemNameAt(3,l, c+ toStr(ti->n/10)+toStr(ti->n%10));
	li->setSubItemNameAt(4,l, c+ TR("#{SC_"+ti->scenery+"}"));
	li->setSubItemNameAt(5,l, c+ fToStr(ti->crtver,1,3));

	//list->setSubItemNameAt(4,l, ti->created);  list->setSubItemNameAt(5,l, ti->modified);  // dates..
	#define toS(clr,v)  (v > 0) ? (String(clr)+"  "+toStr(v)) : " "
	li->setSubItemNameAt(6,l, toS(getClrDiff(ti->diff), ti->diff));
	li->setSubItemNameAt(7,l, toS(getClrRating(ti->rating), ti->rating));
	
	// todo: new, driven laps, date last-
	// not on gui: ti->narrow, underwater..
	li->setSubItemNameAt(8,l, toS("#D070A0",ti->objects));
	li->setSubItemNameAt(9,l, toS("#C09060",ti->obstacles));
	li->setSubItemNameAt(10,l,toS("#80C0FF",ti->fluids));
	li->setSubItemNameAt(11,l,toS("#40FF00",ti->bumps));
	li->setSubItemNameAt(12,l,toS("#FFA030",ti->jumps));
	li->setSubItemNameAt(13,l,toS("#00FFFF",ti->loops));
	li->setSubItemNameAt(14,l,toS("#FFFF00",ti->pipes));
	li->setSubItemNameAt(15,l,toS("#C0C0C0",ti->banked));
	li->setSubItemNameAt(16,l,toS("#C080FF",ti->frenzy));
	li->setSubItemNameAt(17,l,toS("#C0FF00",ti->fields));
	li->setSubItemNameAt(18,l,toS(getClrSum(ti->sum/2), ti->sum));
	li->setSubItemNameAt(19,l,toS(getClrLong(ti->longn), ti->longn));
	if (ui)  {  // user
	li->setSubItemNameAt(20,l,toS(getClrRating(ui->rating), ui->rating));
	li->setSubItemNameAt(21,l,toS(getClrRating(ui->bookm ? 4 : 0), ui->bookm));
	}
	//li->setSubItemNameAt(18,l,clrsDiff[std::min(8, 5*ti->sum/10)]+" "+toStr(ti->sum));
}


//  🆕 Gui Init 🏞️ Track once
//-----------------------------------------------------------------------------------------------------------
void CGuiCom::GuiInitTrack()
{
	Tbi trktab = fTbi("TabTrack");
	Mli2 li = trktab->createWidget<MultiList2>("MultiListBox",0,0,500,300, Align::Left | Align::VStretch);
	li->setColour(Colour(0.8,0.9,0.8));  li->setInheritsAlpha(false);
	trkList = li;
   	li->eventListChangePosition += newDelegate(this, &CGuiCom::listTrackChng);
   	li->setVisible(false);

	scvTracks = fScv("scvTracks");  // gallery
	
	//  🖼️ preview images
	#ifdef SR_EDITOR  // game in Gui_Init
	imgPrv[0] = fImg("TrackImg0");   imgPrv[0]->setImageTexture("PrvView");
	imgTer[0] = fImg("TrkTerImg0");  imgTer[0]->setImageTexture("PrvTer");
	imgMini[0] = fImg("TrackMap0");  imgMini[0]->setImageTexture("PrvRoad");
	initMiniPos(0);
	#endif

	//  🗒️ stats text
	int i;
	for (i=0; i < StTrk; ++i)     stTrk[0][i] = fTxt("st"+toStr(i));
	for (i=0; i < ImStTrk; ++i) imStTrk[0][i] = fImg("ist"+toStr(i));
	for (i=0; i < InfTrk; ++i){  infTrk[0][i] = fTxt("ti"+toStr(i));  imInfTrk[0][i] =  fImg("iti"+toStr(i));  }

	SV* sv;  Ck* ck;  ButtonPtr btn;
	//  ⭐ user
	sv= &svUserRate;  sv->Init("UserRate", &iUserRate, 0, 6);  sv->DefaultI(5);  SevC(UserRate);
	ck= &ckUserBookm;  ck->Init("UserBookm", &bUserBookm);  CevC(UserBookm);
		
	EdC(edTrkFind, "TrkFind", editTrkFind);

	//  📰 views
	CmbC(cmbTrkView, "CmbTrkView", comboTrkView);
	auto* cmb = cmbTrkView;
	cmb->removeAllItems();
	cmb->addItem(TR("#{ViewList}"));  cmb->addItem(TR("#{ViewListUser}"));
	cmb->addItem(TR("#{ViewListDetail}"));  // cmb->addItem(TR("#{ViewGalleryList}"));
	cmb->addItem(TR("#{ViewGallery}"));
	cmb->setIndexSelected(pSet->tracks_view);

	imgTrkIco1 = fImg("TrkView2icons1");
	imgTrkIco2 = fImg("TrkView2icons2");
	
	//  🔻 filter
	BtnC("TrkFilter", btnTrkFilter);  btTrkFilter = btn;
	BtnC("TrkFilterClose", btnTrkFilter);
	ck= &ckTrkFilter;  ck->Init("TracksFilter", &pSet->tracks_filter);  CevC(TrkFilter);
	txtTracksFAll = fTxt("TracksFAll");
	txtTracksFCur = fTxt("TracksFCur");
	
	
	//  🏞️🏛️ columns  ----
	li->removeAllColumns();  int c=0;
	li->addColumn("#C0E0C0""id", colTrk[c++]);  // 0 prefix
	li->addColumn("#D0FFD0"+TR("#{Name}"), colTrk[c++]);  // 1 full
	li->addColumn("#E0FFE0"+TR("#{Name}"), colTrk[c++]);  // 2 short

	li->addColumn("#80FF80""N", colTrk[c++]);   // 3
	li->addColumn("#80FFC0"+TR("#{Scenery}"), colTrk[c++]); // 4
	li->addColumn("#80FF80""ver", colTrk[c++]);  // 5 created- modified-

	li->addColumn("#C0D0FF""!", colTrk[c++]);   // 6 diff
	li->addColumn("#C0E0FF""*", colTrk[c++]);   // 7 rating

	li->addColumn("#FF80C0""o", colTrk[c++]);   // 8 objects
	li->addColumn("#C09060""c", colTrk[c++]);   // 9 obstacles
	li->addColumn("#80C0FF""f", colTrk[c++]);   // 10  fluids
	li->addColumn("#40FF00""B", colTrk[c++]);   // 11  Bumps
	li->addColumn("#FFA030""J", colTrk[c++]);   // 12 Jumps
	li->addColumn("#00FFFF""L", colTrk[c++]);   // 13 Loops
	li->addColumn("#FFFF00""P", colTrk[c++]);   // 14 Pipes
	li->addColumn("#C0C0C0""b", colTrk[c++]);   // 15  banked
	li->addColumn("#C080FF""f", colTrk[c++]);   // 16  frenzy
	li->addColumn("#C0FF00"":", colTrk[c++]);   // 17 fields
	li->addColumn("#C0C0F0""E", colTrk[c++]);   // 18  sum
	li->addColumn("#FFA0A0""l", colTrk[c++]);   // 19  longn

	li->addColumn("#FFFFA0""*", colTrk[c++]);   // 20 user rate
	li->addColumn("#A0FFFF""+", colTrk[c++]);   // 21 user bookm
	li->addColumn(" ", colTrk[c++]);
	
	//  🔻 columns, filters  ---
	for (i=0; i < COL_VIS; ++i)
	{
		ck= &ckTrkColVis[i];  ck->Init("col"+toStr(i), &pSet->col_vis[pSet->tracks_view][i]);  CevC(TrkColVis);
	}
	//ChkUpd_Col();
	for (i=0; i < COL_FIL; ++i)
	{	string si = toStr(i);
		int a = pSet->colFilDef[0][i], b = pSet->colFilDef[1][i];
		sv= &svTrkFilMin[i];  sv->Init("min"+si, &pSet->col_fil[0][i], a,b);  sv->DefaultI(a);  SevC(TrkFil);
		sv= &svTrkFilMax[i];  sv->Init("max"+si, &pSet->col_fil[1][i], a,b);  sv->DefaultI(b);  SevC(TrkFil);
	}

	FillTrackLists();  // once

	li->mSortColumnIndex = pSet->tracks_sort;
	li->mSortUp = pSet->tracks_sortup;

    TrackListUpd(true);  // upd
	listTrackChng(trkList,0);  //-

	ChangeTrackView();
}

void CGuiCom::ChkUpd_Col()
{
	for (int i=0; i < COL_VIS; ++i)
		ckTrkColVis[i].Upd(&pSet->col_vis[pSet->tracks_view][i]);
}


//  🏞️📃 done once to fill tracks list from dirs
//-----------------------------------------------------------------------------------------------------------
void CGuiCom::FillTrackLists()
{
	liTracks.clear();  liTracksUser.clear();
	std::string chkfile = "/scene.xml";

	PATHS::DirList(pathTrk[0], liTracks);
	PATHS::DirList(pathTrk[1], liTracksUser);  //name duplicates
	if (liTracks.size() == 0)
	{
		LogO("Error: NO tracks !!!  in data/tracks/  crashing.");
		exit(-1);
	}

	//  original
	auto i = liTracks.begin();
	while (i != liTracks.end())
	{
		std::string s = pathTrk[0] + *i + chkfile;
		if (!PATHS::FileExists(s))
			i = liTracks.erase(i);
		else  ++i;
	}
	//  user
	i = liTracksUser.begin();
	while (i != liTracksUser.end())
	{
		std::string s = pathTrk[1] + *i + chkfile;
		if (!PATHS::FileExists(s))
			i = liTracksUser.erase(i);
		else  ++i;
	}

	//  get info for track name, from data->tracks
	const auto* data = app->scn->data;
	liTrk.clear();
	for (auto i = liTracks.begin(); i != liTracks.end(); ++i)
	{
		TrkL trl;  trl.name = *i;  //trl.pA = this;

		int id = data->tracks->trkmap[*i];
		trl.ti = id==0 ? 0 : &data->tracks->trks[id-1];

		id = data->user->trkmap[*i];
		trl.ui = id==0 ? 0 : &data->user->trks[id-1];

		liTrk.push_back(trl);
	}
}


///  . .  🏞️🗒️ util tracks stats  . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . 
//----------------------------------------------------------------------------------------------------------------
void CGuiCom::ReadTrkStats()
{
	String sRd = PathListTrk() + "/road.xml";
	String sSc = PathListTrk() + "/scene.xml";

	Scene sc;  //sc.Setup();
	sc.LoadXml(sSc);  // fails to defaults
#ifndef SR_EDITOR  // game
	SplineRoad rd(app->pGame);  rd.LoadFile(sRd,false);  // load

	TIMER tim;  tim.Load(PATHS::Records()+"/"+ pSet->gui.sim_mode+"/"+ sListTrack+".txt", 0.f);
	tim.AddCar(app->gui->sListCar);

	bool reverse = sc.denyReversed ? false : pSet->gui.track_reversed;
	app->gui->ckReverse.setVisible(!sc.denyReversed);  //
	UpdGuiRdStats(&rd,&sc, sListTrack, tim.GetBestLap(0, reverse), reverse, 0);
#else
	SplineRoad rd(app);  rd.LoadFile(sRd,false);  // load
	UpdGuiRdStats(&rd,&sc, sListTrack, 0.f, false, 0);
#endif
}

#ifndef SR_EDITOR  // game
void CGui::ReadTrkStatsChamp(String track, bool reverse)
{
	String sRd = gcom->pathTrk[0] + track + "/road.xml";
	String sSc = gcom->pathTrk[0] + track + "/scene.xml";

	Scene sc;  //sc.Setup();
	sc.LoadXml(sSc);  // fails to defaults
	SplineRoad rd(pGame);  rd.LoadFile(sRd,false);  // load

	TIMER tim;  tim.Load(PATHS::Records()+"/"+ pSet->gui.sim_mode+"/"+ track+".txt", 0.f);
	tim.AddCar(sListCar);

	gcom->UpdGuiRdStats(&rd,&sc, track, tim.GetBestLap(0, reverse), reverse, 1);
}
#endif


#ifndef SR_EDITOR  // game
String CGuiCom::TrkDir() {
	int u = pSet->game.track_user ? 1 : 0;		return pathTrk[u] + pSet->game.track + "/";  }
#else
String CGuiCom::TrkDir() {
	int u = pSet->gui.track_user ? 1 : 0;		return pathTrk[u] + pSet->gui.track + "/";  }
#endif

String CGuiCom::PathListTrk(int user) {
	int u = user == -1 ? bListTrackU : user;	return pathTrk[u] + sListTrack;  }
	
String CGuiCom::PathListTrkPrv(int user, String track) {
	int u = user == -1 ? bListTrackU : user;	return pathTrk[u] + track + "/preview/";  }


bool CGuiCom::TrackExists(String name/*, bool user*/)
{
	// ignore letters case..
	for (auto it = liTracks.begin(); it != liTracks.end(); ++it)
		if (*it == name)  return true;
	for (auto it = liTracksUser.begin(); it != liTracksUser.end(); ++it)
		if (*it == name)  return true;
	return false;
}


void CGuiCom::UpdGuiRdStats(const SplineRoad* rd, const Scene* sc, const String& sTrack,
	float timeCur, bool reverse, int ch)
{
	#ifndef SR_EDITOR  // game
	bool mph = pSet->show_mph;
	#else
	bool mph = false;
	#endif
	float m = mph ? 0.621371f : 1.f;
	String km = mph ? TR(" #{UnitMi}") : TR(" #{UnitKm}");
	String sm = TR(" #{UnitM}");
	
	//  road stats
	//---------------------------------------------------------------------------
	if (sc->tds.empty())  return;
	stTrk[ch][1]->setCaption(fToStr(sc->tds[0].fTerWorldSize*0.001f*m ,1,3) + km);  // 1st ter
	if (!rd)  return;
	float len = rd->st.Length;					//3,5
	bool noRd = len < 0.1f;
	float a;
	
	if (noRd)  //  hide
	{	for (int i=0; i < StTrk; ++i)  if (i != 1)
			stTrk[ch][i]->setCaption("");
		for (int i=0; i < ImStTrk; ++i)
			imStTrk[ch][i]->setAlpha(0.f);
	}else
	{	stTrk[ch][0]->setCaption(fToStr(len*0.001f*m ,1,3) + km);

		stTrk[ch][2]->setCaption(fToStr(rd->st.WidthAvg ,1,3) + sm);  // width
		stTrk[ch][3]->setCaption(fToStr(rd->st.HeightDiff ,0,2) + sm);  // h

		bool h = rd->st.Pipes > 99.f && rd->st.OnTer > 99.f;  // hide bridge 100% when pipe is 100%
		stTrk[ch][4]->setCaption(fToStr(rd->st.OnTer ,0,1));  // ter %
		a = h || rd->st.OnTer < 1.f ? 0.f :  (0.5f + 0.5f * rd->st.OnTer / 100.f);
		stTrk[ch][4]->setAlpha(a);  imStTrk[ch][0]->setAlpha(a);
		
		auto hp = rd->st.HalfPipe, pp = rd->st.Pipes;
		stTrk[ch][9]->setCaption(fToStr(hp ,0,1));  // hP %
		a =      hp < 1.f ? 0.f :  (0.4f + 0.4f * hp / 100.f);
		stTrk[ch][9]->setAlpha(a);  imStTrk[ch][4]->setAlpha(a);

		stTrk[ch][5]->setCaption(fToStr(pp ,0,1));  // P %
		a =      pp < 1.f ? 0.f :  (0.4f + 0.4f * pp / 100.f);
		stTrk[ch][5]->setAlpha(a);  imStTrk[ch][1]->setAlpha(a);

		stTrk[ch][8]->setCaption(fToStr(rd->st.OnPipe,0,1));  // onP %
		a = rd->st.OnPipe < 0.1f ? 0.f : (0.5f + 0.5f * rd->st.OnPipe / 100.f);
		stTrk[ch][8]->setAlpha(a);  imStTrk[ch][3]->setAlpha(a);

		stTrk[ch][6]->setCaption(fToStr(rd->st.bankAvg,0,1)+"°");  // angles degrees
		stTrk[ch][7]->setCaption(fToStr(rd->st.bankMax,0,1)+"°");
		a = std::min(1.f,  0.3f + 0.7f * rd->st.bankMax / 80.f);  //rd->st.bankAvg / 30.f);
		stTrk[ch][6]->setAlpha(a);  stTrk[ch][7]->setAlpha(a);  imStTrk[ch][2]->setAlpha(a);
	}
	#ifndef SR_EDITOR
	// if (app->gui->txTrackAuthor)
	// 	app->gui->txTrackAuthor->setCaption("");  // user trks
	#endif
	auto& data = app->scn->data;

	int id = data->tracks->trkmap[sTrack];
	for (int i=0; i < InfTrk; ++i)
		if (infTrk[ch][i])  infTrk[ch][i]->setCaption("");
	if (id > 0)
	{	const TrackInfo& ti = data->tracks->trks[id-1];

		#define str0(v)  ((v)==0 ? "" : toStr(v))
		#define inf(i,t,m)  infTrk[ch][i]->setCaption(str0(t));\
			imInfTrk[ch][i]->setAlpha(t==0 ? 0.f : std::min(1.f, 0.2f + 0.8f * float(t)/m))

		inf(0, ti.fluids,5);  inf(1, ti.bumps, 4);
		inf(2, ti.jumps, 3);  inf(3, ti.loops, 4);  inf(4, ti.pipes, 5);
		inf(5, ti.banked,4);  inf(6, ti.frenzy,4);
		inf(7, ti.obstacles,3);  inf(8, ti.objects,3);  inf(13, ti.fields,5);

		//  long, sum
		infTrk[ch][11]->setCaption(clrsLong[std::min(iClrsLong-1, ti.longn)] + str0(ti.longn));
		a = 0.5f + 0.5f * std::min(1.f, ti.longn / 24.f);
		imInfTrk[ch][11]->setAlpha(a);  infTrk[ch][11]->setAlpha(a);

		infTrk[ch][12]->setCaption(clrsSum[std::min(9, ti.sum)] + str0(ti.sum));
		a = 0.5f + 0.5f * std::min(1.f, ti.sum / 24.f);
		imInfTrk[ch][12]->setAlpha(a*0.7f);  infTrk[ch][12]->setAlpha(a);

		//  diff, rate
		  infTrk[ch][9]->setCaption(ti.diff==0   ? "" : (getClrDiff(ti.diff) + toStr(ti.diff)));
		imInfTrk[ch][9]->setAlpha(std::min(1.f, 0.2f + 0.8f * ti.diff / 6.f));
		  infTrk[ch][10]->setCaption(ti.rating==0 ? "" : (getClrRating(ti.rating) + toStr(ti.rating)));
		imInfTrk[ch][10]->setAlpha(0.2f + 0.8f * ti.rating / 6.f);

		#ifndef SR_EDITOR
		if (app->gui->txTrackAuthor)
			app->gui->txTrackAuthor->setCaption(ti.author=="CH" ? "CryHam" : ti.author);
		#endif
	}

#ifndef SR_EDITOR  // game
	//  best time, avg vel
	std::string unit = mph ? TR(" #{UnitMph}") : TR(" #{UnitKmh}");
	m = pSet->show_mph ? 2.23693629f : 3.6f;

	//  ⏱️ track time
	float carMul = app->GetCarTimeMul(pSet->gui.car[0], pSet->gui.sim_mode);
	float timeTrk = data->tracks->times[sTrack];
	bool noTrk = timeTrk < 2.f;
	std::string speedTrk = fToStr(len / timeTrk * m, 0,3) + unit;
	float timeT = (/*place*/1 * data->cars->magic * timeTrk + timeTrk) / carMul;
	bool noTm = timeCur < 0.1f || !rd;
	if (ch==1)  noTm = false;  // show track's not current

	stTrk[ch][10]->setCaption(StrTime(noTrk ? 0.f : timeT));
	stTrk[ch][11]->setCaption(noTrk ? "--" : speedTrk);

	if (ch==0)
	if (noTm)
	{	stTrk[ch][12]->setCaption(StrTime(0.f));
		stTrk[ch][13]->setCaption("--");
		stTrk[ch][14]->setCaption("--");
	}else
	{	//  car record
		std::string speed = fToStr(len / timeCur * m, 0,3) + unit;
		stTrk[ch][12]->setCaption(StrTime(timeCur));
		stTrk[ch][13]->setCaption(speed);
		//  points
		float points = 0.f;
		app->GetRacePos(timeCur, timeTrk, carMul, false, &points);
		stTrk[ch][14]->setCaption(fToStr(points ,1,3));
	}
#else
	if (app->gui->trkName)  //
		app->gui->trkName->setCaption(sTrack.c_str());
#endif
  	//  advice, descr 👈
	if (trkDesc[ch])     trkDesc[ch]->setCaption(rd->sTxtDescr);
	if (trkAdvice[ch]) trkAdvice[ch]->setCaption(rd->sTxtAdvice);


	//  ⭐ user rate
	int iu = data->user->trkmap[sListTrack];
	if (iu)
	{	auto& u = data->user->trks[iu-1];
		iUserRate = u.rating;  svUserRate.Upd();
		bUserBookm = u.bookm;  ckUserBookm.Upd();
	}


	//  🖼️ preview images
	//---------------------------------------------------------------------------
#ifndef SR_EDITOR
	if (pSet->dev_no_prvs)  return;
	bool any = pSet->iMenu == MN_Champ ||
		pSet->iMenu == MN_Tutorial || pSet->iMenu == MN_Chall;
#else
	bool any = false;
#endif
	String path = PathListTrkPrv(any ? 0 : -1, sTrack);

	app->prvView.Load(path+"view.jpg");
	app->prvRoad.Load(path+"road.png");
	app->prvTer.Load(path+"terrain.jpg");


	//  start pos on minimap
	//---------------------------------------------------------------------------
	#ifndef SR_EDITOR  // game
	for (int id : {ch, 2})  // also fullscr
	#else
	id = ch;
	#endif
	{
		if (!imgTer[id])  return;
		int i = !rd->isLooped && reverse ? 1 : 0;
		float t = sc->tds[0].fTerWorldSize,  // 1st ter  // todo: end too, if not looped
			xp = sc->startPos[i][1]/t, yp = sc->startPos[i][0]/t;
		
		const IntSize& si = imgTer[id]->getSize(), st = imgMiniPos[id]->getSize();
		int x = (xp + 0.5f) * si.width  - st.width *0.5f,
			y = (yp + 0.5f) * si.height - st.height*0.5f;
		imgMiniPos[id]->setPosition(IntPoint(x,y));

		//  rot
		const float* rot = &sc->startRot[i][0];
		Quaternion q(rot[0],rot[1],rot[2],rot[3]);
		a = q.getPitch().valueRadians();
		if (reverse)  a += PI_d;
		//static float a = 0.f;  a += 0.1f;  //test center
		imgMiniRot[id]->setAngle(a);  // todo: crash after lang change bGI..
	}
}

//  ⭐ user rate
void CGuiCom::slUserRate(SV*)
{
	if (bListTrackU)  return;  //-
	auto& data = app->scn->data;

	int iu = data->user->trkmap[sListTrack];
	if (!iu)  return;
	auto& u = data->user->trks[iu-1];

	u.rating = iUserRate;
	u.bookm = bUserBookm;
}

void CGuiCom::chkUserBookm(Ck*)
{
	slUserRate(0);
}
