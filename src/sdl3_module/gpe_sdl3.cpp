/*
gpe_sdl3.cpp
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

#include "gpe_sdl3.h"

namespace gpe
{
    bool init_sdl3_all_systems()
    {
        bool inittd_succesffully = true;
        //First we initialize SDL3
        if( init_sdl3_main_system() == false )
        {
            error_log->report( "Unable to properly initialize sdl3_main_system! \n" );
            inittd_succesffully = false;
        }

        //Then we begin our window
        if( init_sdl3_window_system() == false )
        {
            error_log->report( "Unable to properly initialize sdl3_window_system! \n" );
            inittd_succesffully = false;
        }

        //We will be using the SDL Graphics System...
        if( init_sdl3_render_package() == false )
        {
            error_log->report( "Unable to properly initialize sdl3_render_package! \n" );
            inittd_succesffully = false;
        }

        if( init_sdl3_cursor_system()  )
        {
            error_log->report( "Cursor system updated to sdl3_cursor_system! \n" );
        }
        else
        {
            error_log->report( "Unable to properly initialize sdl3_cursor_system! \n" );
            inittd_succesffully = false;
        }

        if( init_sdl3_input_system() == false )
        {
            error_log->report( "Unable to properly initialize sdl3_input_system! \n" );
            inittd_succesffully = false;
        }

        if( init_sdl3_font_system() == false )
        {
            error_log->report( "Unable to properly initialize sdl3_font_system! \n" );
            inittd_succesffully = false;
        }

        //We will be using the SDL Audio System...
        if( init_sdl3_mixer_audio_system() == false )
        {
            error_log->report( "Unable to properly initialize sdl3_audio_system! \n" );
            inittd_succesffully = false;
        }

        if( init_sdl3_time_system() == false )
        {
            error_log->report( "Unable to properly initialize sdl3_time_system! \n" );
            inittd_succesffully = false;
        }

        return inittd_succesffully;
    }

    void quit_sdl3_all_systems()
    {

    }

}
