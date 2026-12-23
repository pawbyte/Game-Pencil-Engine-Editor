/*
gpe_sdl3_basic.h
This file is part of:
GAME PENCIL ENGINE
https://www.pawbyte.com/gamepencilengine
Copyright (c) 2014-2024 Nathan Hurde, Chase Lee.

Copyright (c) 2014-2024 PawByte LLC.
Copyright (c) 2014-2024 Game Pencil Engine contributors ( Contributors Page )

SDL3 port by x3ek (https://github.com/x3ek), 2026-12-23

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the “Software”), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

-Game Pencil Engine  - SDL3 Module <https://gamepencil.net/sdl3-module/>


*/

#ifndef gpe_sdl3_basic_h
#define gpe_sdl3_basic_h

#include "../gpe/gpe_error_logger.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#ifdef _WIN32

//#include <SDL_sysWM.h>
//#undef _WIN32_LEAN_AND_MEAN
#endif

namespace gpe
{
    extern bool using_sdl3_system_underneath;
    bool init_sdl3_main_system();
    bool sdl3_is_initted();
    void quit_sdl3_main_system();
}

#endif //gpe_sdl3_basic_h
