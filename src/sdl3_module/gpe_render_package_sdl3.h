/*
gpe_renderer_package_sdl3.h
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

#ifndef gpe_render_package_sdl3_h
#define gpe_render_package_sdl3_h

#include "../gpe/gpe_render_package.h"
#include "../gpe/gpe_render_package_handler.h"

#include "gpe_animiation2d_sdl3.h"
#include "gpe_artist_sdl3.h"
#include "gpe_renderer_sdl3.h"
#include "gpe_texture_sdl3.h"
#include "gpe_texture_target_sdl3.h"
#include "gpe_window_controller_sdl3.h"

namespace gpe
{
    bool init_sdl3_render_package();
    void quit_sdl3_render_package();
}

#endif //gpe_render_package_sdl3_h
