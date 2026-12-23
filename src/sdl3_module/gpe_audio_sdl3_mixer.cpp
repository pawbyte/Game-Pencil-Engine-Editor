/*
gpe_audio_sdl3_mixer.cpp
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

#include "../gpe/gpe_common_includes.h"
#include "gpe_audio_sdl3_mixer.h"
#include "../gpe/gpe_error_logger.h"
#include <cstring>
#include <vector>

namespace gpe
{
    //SDL_mixer 3 plays audio through tracks. Sounds share a pool of them, music has its own.
    static const int max_sound_tracks_sdl3 = 32;
    static MIX_Mixer * main_mixer_sdl3 = NULL;
    static MIX_Track * music_track_sdl3 = NULL;
    static std::vector< MIX_Track * > sound_tracks_sdl3;

    static bool sdl3_mixer_has_decoder( const char * decoder_name )
    {
        for( int i_decoder = 0; i_decoder < MIX_GetNumAudioDecoders(); i_decoder++ )
        {
            const char * found_name = MIX_GetAudioDecoder( i_decoder );
            if( found_name != NULL && strcmp( found_name, decoder_name ) == 0 )
            {
                return true;
            }
        }
        return false;
    }

    static bool sdl3_mixer_play_track( MIX_Track * track, MIX_Audio * audio, float gain, int loops )
    {
        if( !MIX_SetTrackAudio( track, audio ) )
        {
            return false;
        }
        MIX_SetTrackGain( track, gain );
        SDL_PropertiesID play_options = SDL_CreateProperties();
        SDL_SetNumberProperty( play_options, MIX_PROP_PLAY_LOOPS_NUMBER, loops );
        bool track_started = MIX_PlayTrack( track, play_options );
        SDL_DestroyProperties( play_options );
        return track_started;
    }

    //Returns the position of a track that is free to use, or -1 if all are busy
    static int sdl3_mixer_find_free_track()
    {
        for( int i_track = 0; i_track < (int)sound_tracks_sdl3.size(); i_track++ )
        {
            if( !MIX_TrackPlaying( sound_tracks_sdl3[ i_track ] ) && !MIX_TrackPaused( sound_tracks_sdl3[ i_track ] ) )
            {
                return i_track;
            }
        }
        if( (int)sound_tracks_sdl3.size() >= max_sound_tracks_sdl3 )
        {
            return -1;
        }
        MIX_Track * new_track = MIX_CreateTrack( main_mixer_sdl3 );
        if( new_track == NULL )
        {
            return -1;
        }
        sound_tracks_sdl3.push_back( new_track );
        return (int)sound_tracks_sdl3.size() - 1;
    }

    bool init_sdl3_mixer_audio_system( int audio_frequency, SDL_AudioFormat audio_format, int audio_channels )
    {
        error_log->report("-audio_sdl3_system...");
        sound_is_working = false;

        if( !SDL_InitSubSystem( SDL_INIT_AUDIO ) || !MIX_Init() )
        {
            error_log->report( std::string("-- Error initializing SDL_Mixer: ") + SDL_GetError() );
        }
        else
        {
            SDL_AudioSpec mixer_spec;
            mixer_spec.freq = audio_frequency;
            mixer_spec.format = audio_format;
            mixer_spec.channels = audio_channels;
            main_mixer_sdl3 = MIX_CreateMixerDevice( SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &mixer_spec );
            if( main_mixer_sdl3 != NULL )
            {
                music_track_sdl3 = MIX_CreateTrack( main_mixer_sdl3 );
                sound_is_working = music_track_sdl3 != NULL;
            }
            if( !sound_is_working )
            {
                error_log->report( std::string("-- Error opening audio device: ") + SDL_GetError() );
            }
        }

        sound_is_format_supported[ sound_format_ogg ] = sdl3_mixer_has_decoder( "VORBIS" ) || sdl3_mixer_has_decoder( "STBVORBIS" );
        sound_is_format_supported[ sound_format_acc ] = sdl3_mixer_has_decoder( "FLAC" ) || sdl3_mixer_has_decoder( "DRFLAC" );
        sound_is_format_supported[ sound_format_mp3 ] = sdl3_mixer_has_decoder( "MPG123" ) || sdl3_mixer_has_decoder( "DRMP3" );
        sound_is_format_supported[ sound_format_mod ] = sdl3_mixer_has_decoder( "XMP" );
        sound_is_format_supported[ sound_format_wav ] = true;

        if( sound_music_object != NULL )
        {
            delete sound_music_object;
            sound_music_object = NULL;
        }
        sound_music_object = new music_sdl3_mixer("","",-1, -1 );

        if( standard_sound_object != NULL )
        {
            delete standard_sound_object;
            standard_sound_object = NULL;
        }
        standard_sound_object = new sound_sdl3_mixer("","",-1, -1 );
        sound_system_name = "sdl3_mixer";
        return sound_is_working;
    }

    void quit_sdl3_mixer_audio_system()
    {
        error_log->report("Quitting SDL_Mixer....");
        //MIX_Quit destroys every mixer, track and audio object that is left
        main_mixer_sdl3 = NULL;
        music_track_sdl3 = NULL;
        sound_tracks_sdl3.clear();
        MIX_Quit();
        sound_system_name = "undefined";
    }

    sound_sdl3_mixer::sound_sdl3_mixer( std::string s_name, std::string s_file , int group_id_number, int s_id )
    {
        sound_audio = NULL;
        sound_gain = 1.f;
        sound_loaded = false;
        sound_id = s_id;
        sound_name = s_name;
        file_name = s_file;
        load( s_file );
    }

    sound_sdl3_mixer::~sound_sdl3_mixer()
    {
        unload();
    }

    // Get the length of the sound in ms
    int sound_sdl3_mixer::calculate_music_length()
    {
        sound_length_ms_total = 0;
        if( sound_audio == NULL )
        {
            sound_length_ms = 0;
            return 0;
        }
        Sint64 audio_frames = MIX_GetAudioDuration( sound_audio );
        if( audio_frames > 0 )
        {
            sound_length_ms_total = (float)MIX_AudioFramesToMS( sound_audio, audio_frames );
        }
        computer_lengths();
        return sound_length_ms_total;
    }

    sound_base * sound_sdl3_mixer::create_new( std::string s_name, std::string s_file , int group_id_number, int s_id )
    {
        return new sound_sdl3_mixer( s_name, s_file, group_id_number, s_id );
    }

    float sound_sdl3_mixer::get_volume()
    {
        if( sound_audio != NULL )
        {
            return 100.f * sound_gain;
        }
        return -1;
    }

    bool sound_sdl3_mixer::load( std::string s_file)
    {
        unload();
        if( main_mixer_sdl3 != NULL )
        {
            sound_audio = MIX_LoadAudio( main_mixer_sdl3, s_file.c_str(), true );
        }

        if( sound_audio == NULL )
        {
            sound_loaded = false;
            sound_error = SDL_GetError();
            sound_length_ms = 0;
            sound_length_seconds = 0;
            sound_length_minutes = 0;
            sound_length_hours = 0;
            sound_length_days = 0;
        }
        else
        {
            sound_loaded = true;
            sound_error = "";
            calculate_music_length();
        }
        return sound_loaded;
    }

    void sound_sdl3_mixer::pause()
    {
        for( MIX_Track * track : sound_tracks_sdl3 )
        {
            if( sound_audio != NULL && MIX_GetTrackAudio( track ) == sound_audio )
            {
                MIX_PauseTrack( track );
            }
        }
    }

    //Returns the channel the sound plays on, or -1 if it could not be played
    int sound_sdl3_mixer::play( int play_count ,int s_channel )
    {
        if( sound_audio == NULL || main_mixer_sdl3 == NULL )
        {
            return -1;
        }
        if( s_channel < 0 || s_channel >= (int)sound_tracks_sdl3.size() )
        {
            s_channel = sdl3_mixer_find_free_track();
        }
        if( s_channel < 0 || !sdl3_mixer_play_track( sound_tracks_sdl3[ s_channel ], sound_audio, sound_gain, play_count ) )
        {
            return -1;
        }
        return s_channel;
    }

    //The engine's volume goes from 0 to 100, SDL3's gain from 0 to 1
    void sound_sdl3_mixer::set_volume( float vol )
    {
        sound_gain = SDL_clamp( vol / 100.f, 0.f, 1.f );
        for( MIX_Track * track : sound_tracks_sdl3 )
        {
            if( sound_audio != NULL && MIX_GetTrackAudio( track ) == sound_audio )
            {
                MIX_SetTrackGain( track, sound_gain );
            }
        }
    }

    void sound_sdl3_mixer::stop()
    {
        for( MIX_Track * track : sound_tracks_sdl3 )
        {
            if( sound_audio != NULL && MIX_GetTrackAudio( track ) == sound_audio )
            {
                MIX_StopTrack( track, 0 );
            }
        }
    }

    void sound_sdl3_mixer::unload()
    {
        //Once the mixer is gone, MIX_Quit has already freed our audio
        if( sound_audio != NULL && main_mixer_sdl3 != NULL )
        {
            stop();
            MIX_DestroyAudio( sound_audio );
        }
        sound_audio = NULL;
    }

    music_sdl3_mixer::music_sdl3_mixer( std::string s_name, std::string s_file , int group_id_number, int s_id )
    {
        sound_id = s_id;
        sound_name = s_name;
        file_name = s_file;
        music_is_playing = false;
        sdl3_music = NULL;
        load( s_file );
    }

    music_sdl3_mixer::~music_sdl3_mixer()
    {
        unload();
    }

    sound_base * music_sdl3_mixer::create_new( std::string s_name, std::string s_file , int group_id_number, int s_id  )
    {
        return new music_sdl3_mixer( s_name, s_file, group_id_number, s_id);
    }

    music_base * music_sdl3_mixer::create_new_music( std::string s_name, std::string s_file , int group_id_number, int s_id )
    {
        return new music_sdl3_mixer( s_name, s_file, group_id_number, s_id);
    }

    bool music_sdl3_mixer::is_playing()
    {
        return sdl3_music != NULL && music_track_sdl3 != NULL
            && MIX_GetTrackAudio( music_track_sdl3 ) == sdl3_music && MIX_TrackPlaying( music_track_sdl3 );
    }

    bool music_sdl3_mixer::load( std::string s_file )
    {
        unload();
        if( main_mixer_sdl3 != NULL )
        {
            //Music is decoded while it plays, rather than all at once
            sdl3_music = MIX_LoadAudio( main_mixer_sdl3, s_file.c_str(), false );
        }

        if( sdl3_music != NULL )
        {
            sound_loaded = true;
            sound_error = "";
        }
        else
        {
            sound_error = SDL_GetError();
            sound_loaded = false;
        }
        return sound_loaded;
    }

    void music_sdl3_mixer::pause()
    {
        if( is_playing() )
        {
            MIX_PauseTrack( music_track_sdl3 );
        }
    }

    int music_sdl3_mixer::play( int play_count , int s_channel )
    {
        if( sdl3_music != NULL && music_track_sdl3 != NULL )
        {
            return sdl3_mixer_play_track( music_track_sdl3, sdl3_music, 1.f, play_count );
        }
        return false;
    }

    void music_sdl3_mixer::stop()
    {
        if( sdl3_music != NULL && music_track_sdl3 != NULL && MIX_GetTrackAudio( music_track_sdl3 ) == sdl3_music )
        {
            MIX_StopTrack( music_track_sdl3, 0 );
        }
    }

    void music_sdl3_mixer::unload()
    {
        //Once the mixer is gone, MIX_Quit has already freed our audio
        if( sdl3_music != NULL && main_mixer_sdl3 != NULL )
        {
            stop();
            MIX_DestroyAudio( sdl3_music );
        }
        sdl3_music = NULL;
    }
}
