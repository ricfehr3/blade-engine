# Blade Game Engine

A game engine targetting the Gameboy Advance and other nintendo handheld consoles.

## Overview

This is a work-in-progress. I work on this for fun. There's no roadmap. I have loose plans, but these are always subject to change. 

### Current Features
- Event System
- Simple Physics
- Gui Widget System
- Graphics System

### Loose Plans
- Add video playback system from other repo (very stinky resolution)
- Add custom compression video (working on it)

---

## Docs

Run doxygen to get the full docs. This Readme is the only regular markdown file. The others

---

## Quickstart

The base example for this project is the pong clone. This is the default project. To build other games, you need to set the `GAME` variable when calling `make`. Available options are:

__Pong Clone__
``` sh
make GAME=pong
```

__Virtual Picture Gallery__
``` sh
make GAME=gallery
```

### Prerequisites

To compile the game engine, you need to setup the [Devkitpro](https://devkitpro.org/wiki/Getting_Started) toolchain. This provides the cross-compilation environment and provides the compiler/assembler/linker and other build tools for a variety of Nintendo consoles. The engine uses [libtonc](https://gbadev.net/tonc/) for GBA low-level calls, which is included with devkitpro.


:red_circle: ___Fair warning, I only use linux! It should build on Windows and MacOS, but I ain't ever gonna do it.___

### Building

Once Devkitpro is installed and setup, you should be able to build with `make`, so long as your environment variables `DEVKITPRO` and `DEVKITARM` are setup. 

```sh
cd <path-to-repo>
make -j$(nproc)
```

This will generate a couple files, `blade-engine.elf` and `blade-engine.gba` (if you cloned it under another name, it will be the directory name you cloned to). You can then load the `.gba` file into your favorite emulator or flash cart. 

## Subsystems

The blade game engine is separated into multiple subsystems. Most of them are interfaces to implementations at the platform layer.

### General 

[Audio](@ref bl_audio.h): Audio player for songs and sound effects 

[Entity](@ref bl_entity.h): Entity system, players, enemies, coins, or anything that interacts with other entities.

[Event](@ref bl_event.h): Event system for "inter-subsystem" communication. 

[Game State](@ref bl_game_state.h): Game State system to define behavior during states such as "paused", "playing", "loading", etc. 

[GUI](@ref bl_gui.h): Gui widget system. Just puts sprites on the screen for now. I plan to port the gallery games implementation to this for other games. 

[Input](@ref bl_input.h): Input system for reading player input and storing an input state per frame.

[Level](@ref bl_level.h): Level System, each level holds entities to interact with eachother per level.

[Math](@ref bl_math.h): Math functions and constants.

[Memory](@ref bl_memory.h): Memory interface. 

[Text](@ref bl_text.h): On screen text interface.
[Text](source/engine/text/bl_text.h): On screen text interface.

[Video](@ref bl_text.h): Video subsystem.

---

### Additional Sub-Systems

Additional Details for the following systems here:

[__Graphics__](source/engine/graphic/Graphics.md)

[__Physics__](source/engine/physics/Physics.md)

[__Utility__](source/engine/utility/Utility.md)
