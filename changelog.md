# Changelog

### v0.1.1
##### 08.02.2026
- Add Rendering and Resource modules

### v0.1.2
##### 08.02.2026
- Add UIModule add integrate into engine class

### v0.1.3
##### 09.02.2026
- Add ECS module
- Delete all legacy camera mentions

### v0.1.4
##### 12.02.2026
- fixed errors related to UI module

### v0.1.5
##### 14.02.2026
- Implemented input registration in Lua with functions for key and mouse events.  
- Created a cube controller script for movement and rotation using keyboard inputs.  
- Added a simple rotation script for continuous rotation of objects.  
- Established a SceneModule for scene serialization and management.  

### v0.1.6
##### 15.02.2026
- Introduced an EditorCommandHandler for managing editor commands.  
- Add EventBus class  
- Update SceneModule with adding in it SceneManager  
- Fix Camera movement  
- Will show only those components an entity has  

### v0.1.7
##### 18.02.2026
- Enhance mesh rendering  
- Fix gizmo rotation feedback loop

### v0.1.8
##### 20.02.2026
- Bug fix

### v0.1.9
##### 25.02.2026
- Updated ScriptPanel to change default script file extension from .lua to .as.  
- Enhanced UpdateScript method to properly release AngelScript context and module.  
- Modified TransformPanel to handle quaternion rotations using degrees.  
- Improved InspectorWindow to allow adding components via a popup menu.  
- Fixed MenuBarWindow to ensure scene loading only occurs if a valid path is provided.  
- Refactored Engine to initialize AngelScript instead of Lua, removing Lua-related code.  
- Updated EngineCommandHandler to accommodate changes in model loading and component addition.
- Adjusted ModelLoader to return both model and root entity upon loading.  
- Changed ModelManager to return root entity when loading models with ECS.  
- Enhanced SceneManager to properly reset script components when entering play mode.  
- Updated SceneSerializer to handle model components and hierarchy during scene loading.  
- Removed Lua bindings and related files, transitioning to AngelScript bindings.  
- Added new AngelScript bindings and registration API for ECS and input handling.  
- Introduced a sample controller script for player movement using AngelScript.  

### v0.2.0
##### 29.03.2026
yo, long time I haven't updated herre this shit  
- created pch wrapper for std and vendor libraries  
- I forgot what I have added  
- uv tiling or wtf its name is

### v0.2.1
##### 30.06.2026
very long time, im getting lazy  
- added shadow casting to omnidirectional light source
- some minor updates in code appearance (really minor)

### v0.2.3
##### 30.06.2026
- deleted Theme class  
- hard-coded theme in ImGuiManager  
- moved material creating button to material panel cuz its more intuitive I think

### v0.2.4
##### 2.07.2026
- README update  
- rewrote deserialization system to improve, idk, something  
   anyway, its looks better

### v0.2.5
##### 03.07.2026
- added sorting to the hierarchy tab cuz why not

### v0.2.6
##### 03.07.2026
- added list of selectable scenes in the scene tab

### v0.2.7
##### 05.07.2026
- some light and model loading bug fixes

### v0.2.8
##### 05.07.2026
- add AngelScript module to .gitmodules

### v.0.2.9
##### 67.2026  
67676767676767676767677, anyway the changes are:  
- i forgot

### v0.3
##### 18.07.2027
- add main script  
- add CoreModule, ScriptModule  
  → Engine.cpp refactoring

### v0.4
##### 22.07.2026
- add level scripting

### v0.4.1
##### 30.07.2026
- minor update

### v0.5
##### 05.08.2026
- add Blender like ui  
- some refactoring  
- add viewport window  
- add editor camera  
- some other changes

### v0.5.1
##### 21.08.2026
- add reflection for components
- add gameViewportWindow  
- delete unused code  
- tiny changes and bug fixes

### v0.6
##### 19.09.2026
long time no see. im in 11th Grade now and it seems not so difficult as i expected
- implemented relative hard physics into the engine  
→ SphereVsSpehere collisions  
→ basic implementations and adaptations of code from [book](https://gamephysicsweekend.github.io/pdfs/GamePhysicsInOneWeekend.pdf)

### v0.6.1
##### 03.10.2026
- js some physics again  

### v0.6.2
##### 05.10.2026
- add physics panel  

### v0.7
##### 28.10.2026
- implemented convex hull physics  
- auto-generation of convex hulls for 3d models
- rewrite debug shaders for physics for convex hulls  

### v0.8
##### 17.11.2026
- more cool physics  
- scripts are working as thought
- and ofc some bug fixes (i forgot which one)
- better module system
- full refractor od physics code and structure

### v0.8.1
##### 18.11.2026
- add new types of constraints

### v0.9
##### 19.11.2026
- add ImGuiColorTextEdit (goossens fork) and LSP framework to the project  
- implemented text editor for scripts and shaders files

### v0.9.1
##### 21.11.2026
- add RayCast to engine
- implement ray cast to ui for picking objects

### v0.9.2
##### 24.11.2026
- refractor Engine class
- refractor UI module
- add blender like camera control

### v0.9.3
##### 27.11.2026
- refractor renderer forward pipeline
- add post-processing
- add some cool post process shader

### v0.9.4
##### 28.11.2026
- some clean up in class `Renderer`
- rewrite hierarchy component
- add `ForEachChild` method to `ECSWorld` class
- update child-parent relationship interaction in `ModelLoder` and UI

### v0.10
##### 29.11.2026
- add audio, hell yeah

### v0.10.1
##### 30.11.2026
- some code clean up

### v0.11
##### 04.12.2026
- add UBO for camera and lights
- refractor renderer for collecting all frame data once per frame
- delete unnecessary systems

### v0.11.1
##### 05.12.2026
- add `RenderControlPanel`
- add render settings
- add `DebugPass`
- some render clean up
- delete `GLContext` and `GLStateGuard`
- add `RenderStates`
- in general upgraded render performance and code readable

### v0.11.2
- add `SSBO` class
- `GpuInstanceData` was added in `GpuData.h`
- prepared code for instancing 

### v0.11.3
- refractor model loading logic
- prepared code for instancing 

### v0.12
- instancing is done

### v0.12.1
- add light instancing

### v0.13
- update `ShaderObj`

### v0.14
- update rendering with adding transparent materials 

### v0.15
##### 19.12.2026
- parallax mapping is now working. Hell yeah
- i forgot to write a date on last commits

### v0.16
##### 20.12.2026
- idk, editor and game are different build targets now. Thus, i
 can build like games or whatever

### v0.17
- preparing to building game in engine

### v0.18
- add new UI
- add game building
- scripting fixes

### v0.19
##### 28.12.2026
- add basic HUD
- bug fixes
- rewrite scripting registration

### v0.19.1
##### 28.12.2026
- add 'c_UITransfrom'
- adapted engine to work with 'c_UITransform'