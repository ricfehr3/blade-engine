# Blade Game Engine

Hello, thanks for stopping by! Appreciate the time to look at this :)

## Overview

The Blade game engine is my passion project. It aims to target multiple nintendo handhelds, but currently only works on GBA. Each subsystem is platform agnostic and utilizes on [first class abstract data types (ADT)](https://www.adamtornhill.com/Patterns%20in%20C%201.pdf) for platform implementations. 

### Current State

Currently, there are _just enough_ features for me to consider this a true game engine. It is __extremely__ bare bones, though. I plan to keep it _as simple as possible_, but some features are still on the way. Below is an incomplete list of what I'd like to add:

- [ ] Full documentation with doxygen. Currently there's no much substance to the generated docs.
- [ ] Animation controller
- [ ] World collision (side scroller stuff)
- [ ] Combined sprites
- [ ] Implementation of alternate graphics modes, currently only does mode 0 on GBA
- [ ] more to add when I have time...

---

## Quickstart

Right now, the build is setup to make my dogshit pong clone. In the future more games will be added as examples.

### Prerequisites

To compile the game engine, you need to setup the [Devkitpro](https://devkitpro.org/wiki/Getting_Started) toolchain. This provides the cross-compilation environment and provides the compiler/assembler/linker and other build tools for a variety of Nintendo consoles. The engine uses [libtonc](https://gbadev.net/tonc/) for GBA low-level calls, which is included with devkitpro.

:red_circle: ___==Fair warning, I only use linux! It should build on Windows and MacOS, but I ain't ever gonna do it.==___

### Building

Once Devkitpro is installed and setup, you should be able to build with `make`, so long as your environment variables `DEVKITPRO` and `DEVKITARM` are setup. 

```sh
cd <path-to-repo>
make -j$(nproc)
```

This will generate a couple files, `blade-engine.elf` and `blade-engine.gba` (if you cloned it under another name, it will be the directory name you cloned to). You can then load the `.gba` file into your favorite emulator or flash cart. 

## Subsystems

todo

### Audio
### Entity
### Event
### Game States
### Graphics
### Input
### Math
### Memory
### Physics
### Random
### Text
### Timer
