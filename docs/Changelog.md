### What's coming next

This section lists changes not yet released, but committed to repositories stuntrally3 and tracks3.  
WIP means work in progress, unfinished, still being developed.


- **29 New tracks**
- 13 New **vehicles** (marked very fast with ^)
  - 3 Cars: [NG](../data/cars/_previews/NG.jpg) Panther, [LF](../data/cars/_previews/LF.jpg) Tiger, [TV](../data/cars/_previews/TV.jpg) Iguana
  - 3 6-Wheeled: [U7](../data/cars/_previews/U7.jpg) Cricket^, [M6](../data/cars/_previews/M6.jpg) Spider, [W6](../data/cars/_previews/W6.jpg) Hippo  
  - 3 Drones: [Q2](../data/cars/_previews/Q2.jpg) Sparrow^, [Q4](../data/cars/_previews/Q4.jpg) Jay, [Q5](../data/cars/_previews/Q5.jpg) Toucan, 2 Spheres: [O2](../data/cars/_previews/O2.jpg) Ostrich, [O3](../data/cars/_previews/O3.jpg) Emu^
  - 1 Hovercraft: [H3](../data/cars/_previews/H3.jpg) Viper^, 1 Hoverbike: [RY](../data/cars/_previews/RY.jpg) Crane^
  - Renewed vehicle preview images
- New Gameplay element: **Fields**🎆, on few tracks (SciFi, Anomaly and rarely other)  
  - Areas that will affect vehicle (if it's inside). Few types (by color):  
  🟦blue: accelerate, 🟨yellow: antigravity, 🟩green: damping (slow down), 🟥red: teleport, to other location.
  - Gravity can be spherical (pull or push), e.g. on [TinyMoons](https://cryham.org/stuntrally/tracks/?id=Sur12-TinyMoons) or [TestC17-Moons](https://cryham.org/stuntrally/tracks/?id=Sur12-TestC17-Moons) tracks.
- Game
  - Added **ambient sounds**🔊 on some tracks (all with rain, wind, etc.)
  - 🔘Sphere: added boost,
    - flip controls (Q,W) now accelerate down, up
- Hud
  - New **gauges** (for speed, rpm), recolored and with glow, now 14 total
  - Gauges and minimap layouts - changeable type and location on screen
- Gui
  - Track tab extended
    - added halfpipe % icon (green) above pipe (yellow), and on-pipe (red)
    - added new icon for fields (last in difficulties row)
- Editor🏗️
  - Fixed **pick** (Space) for Objects, Emitters, Collectibles, added for Fields, Fluids
    - added: shift-Space to pick none, for placing new (Objects, Collectibles)
  - possible to put trees and bushes as Objects (e.g. for HugeTree track), added all into lists
  - Objects editing
    - added **duplicate** - alt-Ins, for current or selection
    - toggle keys for: 6 - hide, 7 - collision, 8 - shadow  
      hide removes (big, on FloatingIslands) Objects  
      from roadDensity for vegetation, and from road preview for minimap
  - manual world size, in scene.xml <terrains size=""
    - e.g. for [FloatingIslands](https://cryham.org/stuntrally/tracks/?id=Sur10-FloatingIslands), hard to edit, also game has bad: minimap, pacenotes, racing line
  - added all tabs from game's Help, also to editor, after Input
- Added game command line arguments: prv, prvfar, prvnear
  - to start with preview camera setup for making vehicle preview images
- Updated **docs** (a lot) and screenshots
  - also added (sticky) forum topics with posts into docs/, before forum gone
- [multiplayer](Multiplayer.md) added new master/game server to [game config](../config/game-default.cfg) under [ network ]
  - updated Gui tab Server, with games lists
- Updated translations: Russian, Finnish, German fixes


### Version 3.3 - 29.12.2024

- 3 New tracks
- **Sounds**🔊
  - New **vehicle sounds** for: cars (combustion engines), hovercrafts, drones, hovercars
  - New turbo sound and gear shift
- **Effects**, all require (Water) Refractions on, to work
  - **SSAO** (ambient occlusion, on Effects tab)
  - lens flare (sun glow in camera)
  - sunbeams🌄 (rays), most visible on sunset tracks
- Compositor rewrite, created in code
  - SplitScreen
    - uses RTTs, Refractions work, SSAO too
    - fixed Hud gauges, using smaller Hud fonts
  - Apply buttons work for Shadows and Reflections (in game only)
- Game, Gui
  - Setup - Paints tab, new *filter* slider, to show paints only from filter rating and above.  
    But editing paints list must be done w/o filter, on highest value.
    Pressing Random (or Space) sets random from visible list.
  - *Statistics* window with list of completed game tutorials, championships, challenges, collections
  - restored tire trails, but still 1 color, meh
  - updated championships with recent tracks, added couple new challenges and collection with new tracks
- Editor🏗️
  - Split Edit window to Objects (in main menu) own with: Objects, Fluids, Particles, etc
  - Added Effects, same as in game, also in preview camera, renewed track views
  - 3D model preview on top of Gui
  - fixed loading Brushes previews
- Gui
  - all comboboxes open on click (whole area, not just on down arrow)
- WIP code, *NOT used*:
  - WIP ambient track sound (for rain, etc)
  - WIP dynamic objects hit sounds
  - WIP try, *not useful*, no effect on terrain [issue](https://github.com/OGRECave/ogre-next/issues/475)  
    Global Illumination ([GI methods](https://ogrecave.github.io/ogre-next/api/latest/_gi_methods.html): IFD+VCT),
    on new Gui tab Advanced after Effects, has also debug visuals.
- Changed to Inno Setup for Windows installer


### Version 3.2 - 23.09.2024

- Game
  - fixed Multiplayer on Windows, bug was present since SR 3.0
  - **Collection**💎 - new game mode, in menu
    - Collect all gems located on track, for completion or quicker time
    - Hud shows 3D arrows on vehicle, pointing to closest 3 gems
  - More **Lights**💡 - with togglable Options
    - for vehicle: brakes, boost, reverse, *under glow* and for collection gems
- Both
  - New **Vegetation**🌴🌳 - over half of tracks renewed
    - **New Bushes**, separate multiplier and distance options
    - **New** models: Palms, Jungle trees, mushrooms
    - Vegetation on Horizon, new tab in options
    - Limit (total count) option
    - Tree wind animation, WIP, not yet varied by model
    - grass and bushes deform under vehicle
  - **Water Refraction**🌊, depth color, soft border, WIP  
    *does not work in Split Screen - will disable, and won't restore  
    *antialiasing / FSAA does not work with refraction  
  - New **horizons** on more tracks, almost all have it
- Gui
  - New tab on Setup - Paints - Adjust - Under glow for color H,S,V
    - under glow color is auto set by picking paint
  - Main menu 3rd level for Game Types. Separate for Splitscreen and Multiplayer
  - 3D win **cups**🏆 shown on game end
  - Gui shows small track previews for game track / series
  - Gui Tracks view, new mode: **gallery**
  - Added Changes tab in game Help with this Changelog
- Editor🏗️
  - Road: wall type, for decoration walls, rectangular
    - pipe parameter changes it from wide at 0, to square at 0.5 to tall at 1.0
  - New tab Sun - **Wind** 🌪️
    - unified params, affecting: trees, grass, water, weather particles
  - Vegetation materials, possible in presets
  - Edit mode for Collection, key Y
    - Insert/remove gems, move, scale
    - change type (for look, at end of presets.xml)
    - change group (for *more sets* on 1 track)
  - Edit mode for **Fields** 🎆
    - key H toggles, examples on TestC14-Fields
    - Field is a box area, which will act as force fields on vehicle  types:  
      acceleration, anti-gravity, damping - 
    - have factor value, acceleration has also direction
    - *teleporter* - instantly places vehicle in destination, Enter - toggle edit
  - Particles have *direction* yaw, pitch angles
- Other
  - split all.material.json to many files
  - in data dir, added subdirs: models, textures etc


### Version 3.1 - 25.04.2024

- Game
  - 8 New vehicles (Sci-Fi)🚗
    - 3 new types: **hover car, hovercraft, drone**
    - 3 hovering cars: [R1](../data/cars/_previews/R1.jpg), [R2](../data/cars/_previews/R2.jpg), [R3](../data/cars/_previews/R3.jpg). [R1 video](https://www.youtube.com/watch?v=9pE8JPV2M8w)
    - 2 antigravity drones: [Q1](../data/cars/_previews/Q1.jpg) slower, [Q3](../data/cars/_previews/Q3.jpg) incredibly fast and agile
    - 2 racing hovercrafts with propeller: [H1](../data/cars/_previews/H1.jpg), [H2](../data/cars/_previews/H2.jpg)
    - fast car [YG](../data/cars/_previews/YG.jpg)
  - New speed sensitive steering tab and settings for Hover type vehicles on tab Setup - Steering
    - Steering range multiplier(s) for Surface affect graph and whole group
- Tracks
  - 1 New: Wnt19-Downhill
  - **New skies**⛅. Replaced all old 4k with new 8k ones on all tracks
  - Many updated with new **horizons**, few with objects etc
- Editor🏗️
  - WIP 4 New video tutorials, on [Editor page](Editor.md), in [playlist](https://www.youtube.com/playlist?list=PLU7SCFz6w40PY3L8qFNTe4DRq_W6ofs1d)
  - Changing object material, sets defined in [presets.xml](../config/presets.xml)
  - Toggle static for dynamic object, no `*_static.mesh`
  - Fix alt-J crash, shortcuts
  - Fix **New/duplicate** track. Was having garbage for horizons, no other roads. Delete track too
  - **Export** track to Rigs of Rods added, using SR 2.x meshes
    - New tabs, settings, converters, [info here](EditorExportRoR.md)
- Both
  - New tab Options - Screen - GUI with scales for *font size* and windows margin size, all need restart
  - Screen and Video tabs with render system options, WIP few not done  
    - Vsync works immediately, but Resolution, Fullscreen, Antialiasing need restart  
  - Added Japanese font and quick, basic translation (could be wrong)  
  - Linux binary release


### Version 3.0 beta - 3.12.2023

- Stunt Rally 3 is continuing last SR 2.x.  
- 26 New tracks
- Graphics - moved to Ogre-Next 3.0
  - A **lot smoother and higher Fps**📈, also in split screen
    - No vegetation lags. Auto HW instancing. Good Fps with many objects/buildings, and road points in editor
  - Vegetation models - no impostors, now using meshes with LODs
    - Graphics Detail tab has new setting - for far Vegetation/Objects geometry reduction, aka LOD bias
  - **Horizons**🏞️ - far terrains on many tracks, great landscape views
  - PBS materials - with roughness and fresnel/metalness. WIP, can be improved
    - New vehicle materials - with more parameters and new look
    - Color changing **paints**🎨, 3 colors (on Gui) at once depending on view angle
    - New paints - Big set, over **450** total
    - [Materials](Materials.md) in new .json format with more possibilities e.g. detail maps
    - New syntax and new (more complicated) **HLMS** shaders, comparison and details in [Developing](Developing.md)🛠️
  - Better glass pipes - sorted, no random blinking
  - Vehicle front **lights**💡 - new tab Lights in Graphics options, toggle key, WIP grass is not lit
- Game
  - Up to 6 players in Splitscreen or Multiplayer
  - *Splitscreen* 3D Hud available for each player: checkpoint arrow, beam, pacenotes, racing line
- Gui
  - Game Setup - Paints tab with more sliders and
    - Dynamic list with groups - Add,Delete,Load,Save buttons - saved in paints.ini
  - Tracks list: 3rd view
    - New columns with **user**'s track rating (slider) and bookmark (checkbox) for better orientation
  - Game window title showing mode and players count, changing color
  - More info on Fps bar (F11), colors from values (orange and red are very high), info on Gui
  - Settings for using cache and shaders debug, mouse capture and ogre dialog show.
- New **Material Editor**
  - Alt-F both in game and editor. Can save json, needs adjusting after, [info](Materials.md)
- Moved [**translations**](Localization.md) to [Weblate]((https://hosted.weblate.org/projects/stunt-rally-3/stunt-rally-3/))
- Editor🏗️
  - Many **terrains** - new Gui buttons: < Previous, > Next, + Add, X Delete, top right (same for Roads)
    - Enter - goes to next terrain, while editing with brushes (outside Gui)
  - Terrain **Brushes** - new set, 169 total
    - Dynamic list with groups - Add,Delete,Load,Save buttons - saved in brushes.ini and png (but slow)
    - Brush parameters - New tab with sliders and **Random** buttons. Colored values
    - Grid brushes, 3×3, 5×5 etc - can repeat N-gon type, repeat in OfsY parameter
  - Bigger terrain heightmaps - available, with good Fps. File size shown (2k is 16MB, 4k is 67MB!)
  - New tabs Fluids and Particles with lists (Alt-X) for easier picking, colored names
  - **Focus camera** on current (object, fluid, road point, anything) - key \
  - Fluids quality (diffuse, refract (not done yet), reflect) keys 1,2 - to reduce rendering when many on track
  - Update now saves terrain heightmaps, so F5 won't undo after
  - Particles scale - new parameter for size e.g. for bigger clouds in distance (keys K,L)
  - Terrain circle cursor - same size far/near, animated
  - Grass layer color - can pick any, no ColorMap combo
  - Sky preview map shown on Sky tab
  - Hud hide and Trail show checkboxes. New tab View, split from Settings
- Sources
  - Require building latest Ogre-Next and MyGui-Next fork from sources. Info in git [Building](Building.md) file
  - Reworked base class and new AppGui class, common for game and editor
  - Added **emojis**, for better code orientation in key sections and methods. Quick guide in [emojis file](../src/emojis.txt)
  - Only tinyxml2 used now, no tinyxml
  - Game and Editor tools can be started passing command line **argument**(s)
    - **cfg or config** forces showing Ogre dialog with screen and rendering options
    - Starting with ? shows help for all. In code search for _Tool_ or references to MainEntryPoints::args
- **Bugs** and notable **missing** features from SR 2.8, not yet present in SR 3.0:
  - broken multiplayer on Windows
  - Video options: Resolution, Vsync, Antialiasing, etc are not on Gui, but in Ogre dialog before start. No Limit Fps
    - Can't change them without quit. Also possibly alt-tab could require track reload on Windows.
  - Terrain shadowmap, Fluids: depth color, Refraction, smooth border. Grass deform, Trees wind.
  - HUD: minimap terrain or border, bad other position markers, bad in splitscreen: gauges, minimaps, digits etc
  - Editor
    - Slower road editing (~20 Fps not 60), added skip. Full Rebuild (B) takes quite _long_, columns need it
    - Bad reflection in editor F7 camera, less Fps (minimap RTTs don't skip, no terrain+road mode)
    - Object pick errors,  moved Terrains bad edit cursor pos
  - On older PCs: slower track loading (e.g. 5 sec not 1) and few lags due to long shaders compilation etc
  - Generally lighting changed due to sRGB colors (also using gamma to fix 1.15)
    - Every color in e.g. sun, particles, materials etc needs adjusting when converting from SR 2.x (make it darker, more saturated)
  - Grass not lit by vehicle lights, particles are unlit
  
  ----
  Old SR 2.x changelog [here](https://github.com/stuntrally/stuntrally/blob/master/docs/changelog.md)
