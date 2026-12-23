/*
gpe_sdl3_basic.cpp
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

#include "gpe_sdl3_basic.h"

namespace gpe
{
    bool using_sdl3_system_underneath;

    //initialize sdl
    bool init_sdl3_main_system()
    {
        //Initialize all SDL subsystems
        error_log->report("--Starting SDL3...");

        error_log->report("--SDL3 systems started...");

        if( !SDL_Init( SDL_INIT_VIDEO ) )
        {
            error_log->report("---Error initializing SDL3!");
            return false;
        }


        error_log->report("--Attempting to initialize SDL3_INIT_EVENTS");
        if( !SDL_InitSubSystem( SDL_INIT_EVENTS ) )
        {
            error_log->report("---Error initializing SDL3_INIT_EVENTS");
            return false;
        }


        error_log->report("--Attempting to initialize SDL_INIT_JOYSTICK");
        if( !SDL_InitSubSystem( SDL_INIT_JOYSTICK ) )
        {
            error_log->report("---Error initializing SDL_INIT_JOYSTICK");
            return false;
        }

        error_log->report("--Attempting to initialize SDL3_INIT_gamepad");
        if( !SDL_InitSubSystem( SDL_INIT_GAMEPAD ) )
        {
            error_log->report("---Error initializing SDL3_INIT_gamepad");
            return false;
        }

        error_log->report("--Attempting to initialize SDL3_INIT_HAPTIC");
        if( !SDL_InitSubSystem( SDL_INIT_HAPTIC ) )
        {
            error_log->report("---Error initializing SDL3_INIT_HAPTIC");
            return false;
        }

        error_log->report("-Setting event system..");

        //enable the event state, cursor and sdl3_img
        SDL_SetEventEnabled( SDL_EVENT_DROP_FILE, true );
        SDL_ShowCursor();

        using_sdl3_system_underneath = true;
        return true;
    }

    bool sdl3_is_initted()
    {
        return using_sdl3_system_underneath;
    }

    void quit_sdl3_main_system()
    {
        SDL_Quit();
        using_sdl3_system_underneath = false;
    }
}
