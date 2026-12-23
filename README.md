![](https://raw.githubusercontent.com/pawbyte/Game-Pencil-Engine/master/logo_black.png)

The Game Pencil Engine Version 1.4.1 and beyond!
================================================

![](https://raw.githubusercontent.com/pawbyte/Game-Pencil-Engine/master/screenshots/ss4.png)
![](https://raw.githubusercontent.com/pawbyte/Game-Pencil-Engine/master/screenshots/ss3.png)
![](https://raw.githubusercontent.com/pawbyte/Game-Pencil-Engine/master/screenshots/ss2.png)
![](https://raw.githubusercontent.com/pawbyte/Game-Pencil-Engine/master/screenshots/ss1.png)

![GitHub](https://img.shields.io/github/license/pawbyte/Game-Pencil-Engine?style=for-the-badge)
![GitHub last commit](https://img.shields.io/github/last-commit/pawbyte/Game-Pencil-Engine?style=for-the-badge)


![Discord](https://img.shields.io/discord/799620485947064321?logo=discord&style=for-the-badge)

*New files added to github, but does not currently compile to C++, pending a few changes*

Please look at our [Website](https://gamepencil.net/) and take a look around!

If you have any questions or comments: feel free to email us at <help@pawbyte.com>

Additionally, please report all bugs in the [issues](https://github.com/pawbyte/Game-Pencil-Engine/issues) portion of the github page or use our [Trello page](https://trello.com/b/QoLoJUwn/game-pencil-roadmap).


Donate to make Game Pencil Engine greater
=========================================
Work on this engine is not possible without funding. The amount of time it takes to update the codebases, create examples, tutorials and more is quite expensive. Please consider either a one-time or monthly donation to keep this engine going and more frequently updated. 

We have a [Patreon Page](https://www.patreon.com/pawbyte?ty=h) that you can help fund future developments of Pencil Engine and to help us kickstart new projects!

There is also a [PayPal](http://www.pawbyte.com/donate/) one time donation method as well. 

I appreciate your generousity and moving this project forward. 


Building
========

Please checkout our guide for building from source [here](https://pawbyte.com/building-game-pencil-from-source-code/).

Currently, only the SDL2 module is completed, but more are underway, for those unfamiliar with linking dependencies this will help you get Game Pencil running on Windows, Mac, Linux and FreeBSD.

### Building with CMake

The editor can be built against SDL2 (the default) or SDL3. Each needs the matching SDL_image, SDL_mixer and SDL_ttf libraries. SDL3 must be 3.2.12 or newer.

```
cmake -S . -B build -DGPE_SDL_VERSION=3
cmake --build build
./build/gpe_editor
```

On macOS the SDL3 libraries can be installed with `brew install cmake sdl3 sdl3_image sdl3_mixer sdl3_ttf`.

On Windows use MinGW-w64, as the code does not build with Visual Studio. Pass the SDL MinGW development packages in `CMAKE_PREFIX_PATH`, and copy their DLLs next to `gpe_editor.exe`.

Documentation
=============
If you would like to see our documentation to this project, go [here](http://docs.pawbyte.com/)

Discord Chat
======
![Discord](https://img.shields.io/discord/799620485947064321?logo=discord&style=for-the-badge)

Come and  [join our discord server](https://discord.gg/dCrCwrQutP)!  Here, you can engage in chats about game pencil, get help and even voice chat the developers and users!

Forums
======
Become a member on our [forum](http://forums.pawbyte.com/)!  Here, you can find help and talk directly with the developers of this project!

Download Newest Version
=======================
If you would like to download the newest version of the engine, go [here](https://gamepencil.net/)


Coding with Game Pencil Engine
=======================

This editor is coded completely in C/C++ and uses a modular design for display, input, output and audio.

Currently, the first modular block is SDL2, with plans to expand to SFML, OPENGL and Vulkan in later updates.

Please note that using the .MP3/.MP4 formats is strongly not recommended due to licensing fees.


Building Game Pencil From Source Code
=====================================
We have made a helpful guide on how to compile Game Pencil from source [here](https://docs.gamepencil.net/docs/building)

Developers
----------
[theweirdn8](https://github.com/theweirdn8)
![](https://avatars0.githubusercontent.com/u/3193947?v=4&s=100)
and
[clee231](https://github.com/clee231)
![](https://avatars0.githubusercontent.com/u/1387910?v=4&s=100)


