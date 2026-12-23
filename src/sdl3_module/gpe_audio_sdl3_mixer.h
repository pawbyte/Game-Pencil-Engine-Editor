/*
gpe_audio_sdl3_mixer.h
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

#ifndef gpe_audio_sdl3_mixer_h
#define gpe_audio_sdl3_mixer_h

#include <SDL3_mixer/SDL_mixer.h>
#include "../gpe/gpe_audio_base.h"
namespace gpe
{
    class sound_sdl3_mixer: public sound_base
    {
        private:
            MIX_Audio * sound_audio;
            float sound_gain;
        public:
            sound_sdl3_mixer( std::string s_name, std::string s_file , int group_id_number =-1, int s_id = -1 );
            ~sound_sdl3_mixer();
            int calculate_music_length();
            sound_base * create_new( std::string s_name, std::string s_file , int group_id_number =-1, int s_id = -1 );
            float get_volume();

            bool load( std::string s_file );
            void pause();
            int play( int play_count = 0, int s_channel = -1 );
            void set_volume( float vol );
            void stop();
            void unload();
    };

    class music_sdl3_mixer: public music_base
    {
        private:
            MIX_Audio * sdl3_music;
        public:
            music_sdl3_mixer( std::string s_name, std::string s_file , int group_id_number =-1, int s_id = -1 );
            ~music_sdl3_mixer();
            sound_base * create_new( std::string s_name, std::string s_file , int group_id_number =-1, int s_id = -1);
            music_base * create_new_music( std::string s_name, std::string s_file , int group_id_number =-1, int s_id = -1 );
            bool is_playing();
            bool load( std::string s_file );
            void pause();
            int play( int play_count = 0, int s_channel = -1 );
            void stop();
            void unload();
    };

    class audio_controller_sdl3_mixer: public audio_controller_base
    {
        protected:


        public:
            audio_controller_sdl3_mixer();
            ~audio_controller_sdl3_mixer();
    };

    bool init_sdl3_mixer_audio_system( int audio_frequency = 44100, SDL_AudioFormat audio_format = SDL_AUDIO_S16, int audio_channels = 2 );
    void quit_sdl3_mixer_audio_system();
}

#endif //gpe_audio_sdl3_h
