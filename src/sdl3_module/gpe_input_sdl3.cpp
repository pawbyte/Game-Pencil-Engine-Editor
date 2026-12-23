/*
gpe_input_sdl3.cpp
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

#include "gpe_input_sdl3.h"
#include "gpe_window_controller_sdl3.h"

namespace gpe
{
    gamepad_sdl3::gamepad_sdl3()
    {
        joy_sdl3_id = -1;
        assigned_sdl3_controller = NULL;
        system_handler = "sdl";
    }

    gamepad_sdl3::~gamepad_sdl3()
    {

    }


    void gamepad_sdl3::handle_input()
    {
        gamepad_base::handle_input();
    }

    void gamepad_sdl3::pure_reset()
    {
        gamepad_base::pure_reset();
        if( assigned_sdl3_controller!=NULL )
        {
            //SDL_gamepadClose( assigned_sdl3_controller );
            //assigned_sdl3_controller = NULL;

            assigned_sdl3_controller = NULL;
        }
        joy_sdl3_id = -1;
    }

    void gamepad_sdl3::reset_gamepad()
    {
        gamepad_base::reset_gamepad();
    }

    void gamepad_sdl3::reset_temp_input()
    {
        gamepad_base::reset_temp_input();
    }

    void gamepad_sdl3::setup_default_mapping( bool map_buttons, bool mapAxis)
    {
        gamepad_base::setup_default_mapping( map_buttons, mapAxis );
        if( map_buttons)
        {
            //Maps the default controller buttons
             button_map[gp_but0] = SDL_GAMEPAD_BUTTON_SOUTH;
             button_map[gp_but1] = SDL_GAMEPAD_BUTTON_EAST;
             button_map[gp_but2] = SDL_GAMEPAD_BUTTON_WEST;
             button_map[gp_but3] = SDL_GAMEPAD_BUTTON_NORTH;

             button_map[gp_left] = SDL_GAMEPAD_BUTTON_DPAD_LEFT;
             button_map[gp_right] = SDL_GAMEPAD_BUTTON_DPAD_RIGHT;
             button_map[gp_up] = SDL_GAMEPAD_BUTTON_DPAD_UP;
             button_map[gp_down] = SDL_GAMEPAD_BUTTON_DPAD_DOWN;

             button_map[gp_l1] = SDL_GAMEPAD_BUTTON_LEFT_SHOULDER;
             button_map[gp_r1] = SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER;

             button_map[gp_l3] = SDL_GAMEPAD_BUTTON_LEFT_STICK;
             button_map[gp_r3] = SDL_GAMEPAD_BUTTON_RIGHT_STICK;

             button_map[gp_home] = SDL_GAMEPAD_BUTTON_GUIDE;
             button_map[gp_select] = SDL_GAMEPAD_BUTTON_BACK;
             button_map[gp_start] = SDL_GAMEPAD_BUTTON_START;
        }

        if( mapAxis )
        {
            axes_map[ gp_joystick_left_x ] = SDL_GAMEPAD_AXIS_LEFTX;
            axes_map[ gp_joystick_left_y ] = SDL_GAMEPAD_AXIS_LEFTY;

            axes_map[ gp_joystick_right_x ] = SDL_GAMEPAD_AXIS_RIGHTX;
            axes_map[ gp_joystick_right_y ] = SDL_GAMEPAD_AXIS_RIGHTY;

            axes_map[ gp_joystick_trigger_left ] = SDL_GAMEPAD_AXIS_LEFT_TRIGGER;
            axes_map[ gp_joystick_trigger_right ] = SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
        }
    }

    input_manager_sdl3::input_manager_sdl3()
    {
        SDL_AddGamepadMappingsFromFile("gamepaddb.txt");
        SDL_StartTextInput( window_controller_main_sdl3->get_sdl3_window() );
        manager_type = "sdl";

        for( int og_gamepad_id = gp_max_devices; og_gamepad_id >=0 ; og_gamepad_id--)
        {
            if( game_pads[ og_gamepad_id ] == nullptr )
            {
                delete game_pads[ og_gamepad_id ];
                game_pads[ og_gamepad_id ] = nullptr;
            }
        }

        //Creates the gamepads
        for( int i_gamepad = 0; i_gamepad < gp_max_devices; i_gamepad++ )
        {
            game_pads[ i_gamepad ] = game_pads_sdl3[i_gamepad] = new gamepad_sdl3();
        }


        key_bind_qwerty();
    }

    input_manager_sdl3::~input_manager_sdl3()
    {

    }

    bool input_manager_sdl3::clipboard_empty()
    {
        return !SDL_HasClipboardText();
    }

    bool input_manager_sdl3::clipboard_set( std::string new_clipboard_string)
    {
        //The engine expects 0 on success, as SDL2 returned
        return !SDL_SetClipboardText( new_clipboard_string.c_str() );
    }

    std::string input_manager_sdl3::clipboard_string()
    {
        char * clipboard_text = SDL_GetClipboardText();
        std::string returned_text = clipboard_text != NULL ? clipboard_text : "";
        SDL_free( clipboard_text );
        return returned_text;
    }

    void input_manager_sdl3::convert_event_input( )
    {
        if( event_container == NULL )
        {
            error_log->report("Unable to convert event container, it's null!");
            return;
        }

        if( sdl3_input_event.type >= SDL_EVENT_WINDOW_FIRST && sdl3_input_event.type <= SDL_EVENT_WINDOW_LAST )
        {
            event_container->reset_event();

            event_container->event_time = SDL_NS_TO_MS( sdl3_input_event.window.timestamp );
            event_container->window_id = sdl3_input_event.window.windowID;

            switch( sdl3_input_event.type )
            {
                //Get new dimensions and repaint on window size change
                case SDL_EVENT_WINDOW_RESIZED:
                    event_container->event_type = input_event_type::window_resized_event;
                    event_container->window_resize_w = sdl3_input_event.window.data1;
                    event_container->window_resize_h = sdl3_input_event.window.data2;
                break;

                case SDL_EVENT_WINDOW_MINIMIZED:
                    event_container->event_type = input_event_type::window_minimized_event;
                break;

                case SDL_EVENT_WINDOW_MAXIMIZED:
                    event_container->event_type = input_event_type::window_maximized_event;
                break;

                case SDL_EVENT_WINDOW_MOUSE_ENTER:
                    event_container->event_type = input_event_type::window_entered_event;
                break;

                case SDL_EVENT_WINDOW_MOUSE_LEAVE:
                    event_container->event_type = input_event_type::window_leave_event;
                break;

                case SDL_EVENT_WINDOW_FOCUS_GAINED:
                    event_container->event_type = input_event_type::window_focus_gained_event;
                break;

                case SDL_EVENT_WINDOW_FOCUS_LOST:
                    event_container->event_type = input_event_type::window_focus_lost_event;
                break;

                case SDL_EVENT_WINDOW_EXPOSED:
                    event_container->event_type = input_event_type::window_exposed_event;
                break;

                case SDL_EVENT_WINDOW_HIDDEN:
                    event_container->event_type = input_event_type::window_hidden_event;
                break;

                case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                    event_container->event_type = input_event_type::window_closed_event;
                break;

                case SDL_EVENT_WINDOW_SHOWN:
                case SDL_EVENT_WINDOW_RESTORED:
                    event_container->event_type = input_event_type::window_shown_event;
                break;
            }
        }
    }


    int input_manager_sdl3::gamepad_find_slot( SDL_JoystickID instance_id )
    {
        for( int i_gamepad = 0; i_gamepad < gp_max_devices; i_gamepad++ )
        {
            if( game_pads_sdl3[ i_gamepad ]->joy_sdl3_id == (int)instance_id )
            {
                return i_gamepad;
            }
        }
        return -1;
    }

    bool input_manager_sdl3::gamepad_detect_all()
    {
        input_manager_base::gamepad_detect_all();

        int found_gamepad_count = 0;
        SDL_JoystickID * found_gamepads = SDL_GetGamepads( &found_gamepad_count );

        if( debug_input )
        {
            error_log->report("Attempting to process ["+ stg_ex::int_to_string( found_gamepad_count )+"] gamepads...");
        }

        for( int i_gamepad = 0; found_gamepads != NULL && i_gamepad < found_gamepad_count; i_gamepad++ )
        {
            gamepad_setup( (int)found_gamepads[ i_gamepad ] );
        }
        SDL_free( found_gamepads );

        if( gamepad_current_count > 0 )
        {
            return true;
        }
        if( debug_input )
        {
            error_log->report("    No Game Controllers found...");
        }
        return false;
    }

    //gamepad_id is the SDL joystick instance id
    bool input_manager_sdl3::gamepad_disconnect( int gamepad_id )
    {
        input_manager_base::gamepad_disconnect( gamepad_id );
        int gamepad_slot = gamepad_find_slot( (SDL_JoystickID)gamepad_id );
        if( gamepad_slot >= 0 )
        {
            game_pads_sdl3[ gamepad_slot ]->pure_reset();
            game_pads_sdl3[ gamepad_slot ]->set_connected( false );
            if( gamepad_current_count > 0 )
            {
                gamepad_current_count--;
            }
        }
        SDL_CloseGamepad( SDL_GetGamepadFromID( (SDL_JoystickID)gamepad_id ) );
        if( debug_input )
        {
            error_log->report("gamepad["+ stg_ex::int_to_string(gamepad_id )+"] disconnected..." );
        }
        return true;
    }

    //gamepad_id is the SDL joystick instance id
    bool input_manager_sdl3::gamepad_setup( int gamepad_id )
    {
        SDL_JoystickID instance_id = (SDL_JoystickID)gamepad_id;
        if( !SDL_IsGamepad( instance_id ) || gamepad_current_count < 0 || gamepad_current_count >= gp_max_devices )
        {
            return false;
        }

        //Already opened gamepads are reused, as every open needs its own close
        SDL_Gamepad * found_gamepad = SDL_GetGamepadFromID( instance_id );
        if( found_gamepad == NULL )
        {
            found_gamepad = SDL_OpenGamepad( instance_id );
        }
        if( found_gamepad == NULL )
        {
            if( debug_input )
            {
                error_log->report("Unable to open gamepad ("+ stg_ex::int_to_string( gamepad_id )+"):    ["+SDL_GetError()+"].");
            }
            return false;
        }

        gamepad_sdl3 * new_gamepad = game_pads_sdl3[ gamepad_current_count ];
        new_gamepad->assigned_sdl3_controller = SDL_GetGamepadJoystick( found_gamepad );
        new_gamepad->joy_sdl3_id = gamepad_id;
        const char * gamepad_name = SDL_GetGamepadName( found_gamepad );
        new_gamepad->set_name( gamepad_name != NULL ? gamepad_name : "" );
        new_gamepad->set_connected( true );
        new_gamepad->setup_default_mapping();
        gamepad_current_count++;
        return true;
    }

    void input_manager_sdl3::handle_input(bool dump_event, bool is_embedded )
    {
        SDL_UpdateJoysticks();

        handle_input_start( dump_event, is_embedded );


        std::vector < int > addControllerList;
        std::vector < int > removeControllerList;

        /* Check for events */
        int cbutton = -1;
        int frame_wait = 2; /* anything less than 16 ms is good */
        unsigned tries = 3; /* use UINT_MAX for no effective limit */
        int fControllerInputId = 0;
        gamepad_sdl3 *  tempController = NULL;
        float  tempAxisValue  = 0.0;

        while (SDL_PollEvent( &sdl3_input_event) )
        {
            if( sdl3_input_event.type >= SDL_EVENT_WINDOW_FIRST && sdl3_input_event.type <= SDL_EVENT_WINDOW_LAST )
            {
                input_received = true;
                kb_input_received = false;
                //Window related events
                if( rph!=NULL )
                {
                    convert_event_input();
                    rph->process_event( event_container );
                    //reset_all_input();
                }
                continue;
            }

            switch(sdl3_input_event.type)
            {

                case SDL_EVENT_QUIT:
                    input_received = true;
                    kb_input_received = true;
                    if( is_embedded==false)
                    {
                        //User requests quit
                        exit_requested = true;
                    }
                break;


                case (SDL_EVENT_DROP_FILE):
                    // In case if dropped file
                    files_dropped_list.push_back( sdl3_input_event.drop.data ); //SDL owns this string
                    input_received = true;
                    kb_input_received = true;
                break;

                //Game Controller Input
                case SDL_EVENT_GAMEPAD_ADDED:
                    //For reasons, we will just add to them a list and manage em at the end
                    addControllerList.push_back( sdl3_input_event.gdevice.which );
                break;

                case SDL_EVENT_GAMEPAD_REMOVED:
                    //For reasons, we will just add to them a list and manage em at the end
                    removeControllerList.push_back( sdl3_input_event.gdevice.which );
                break;

                case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
                    fControllerInputId = gamepad_find_slot( sdl3_input_event.gdevice.which );
                    if( debug_input )
                    {
                        error_log->report("_button[" + stg_ex::int_to_string( sdl3_input_event.gbutton.button) + "] on controller [" + stg_ex::int_to_string(fControllerInputId  )+"]  fired...");
                    }
                    if( fControllerInputId >= 0 && fControllerInputId < gp_max_devices )
                    {
                        tempController = game_pads_sdl3[ fControllerInputId ];
                        if( gamepad_requires_input || tempController->is_connected() == false )
                        {
                            tempController->set_connected( true );
                        }
                        for (  cbutton = 0;  cbutton < gp_button_count; cbutton++ )
                        {
                            if ( sdl3_input_event.gbutton.button == tempController->button_map[cbutton] )
                            {
                                tempController->button_button[ tempController->button_map[cbutton] ] = true;
                                tempController->button_pressed[ tempController->button_map[cbutton] ] = true;
                            }
                        }
                    }
                break;

                case SDL_EVENT_GAMEPAD_BUTTON_UP:
                    fControllerInputId = gamepad_find_slot( sdl3_input_event.gdevice.which );
                    if( debug_input )
                    {
                        error_log->report("_button[" + stg_ex::int_to_string( sdl3_input_event.gbutton.button) + "] on controller [" + stg_ex::int_to_string( fControllerInputId )+"] released...");
                    }
                    if( fControllerInputId >= 0 && fControllerInputId < gp_max_devices )
                    {
                        tempController = game_pads_sdl3[ fControllerInputId ];
                        for (  cbutton = 0;  cbutton < gp_button_count; cbutton++)
                        {
                            if ( sdl3_input_event.gbutton.button == tempController->button_map[cbutton] )
                            {
                                tempController->button_button[ tempController->button_map[cbutton] ] = false;
                                tempController->button_pressed[ tempController->button_map[cbutton] ] = false;
                            }
                        }
                    }
                break;

                case SDL_EVENT_GAMEPAD_AXIS_MOTION:
                    fControllerInputId = gamepad_find_slot( sdl3_input_event.gdevice.which );
                    if( fControllerInputId >= 0 && fControllerInputId < gp_max_devices )
                    {
                        tempController = game_pads_sdl3[ fControllerInputId ];
                        if( gamepad_requires_input || tempController->is_connected() == false )
                        {
                            tempController->set_connected( true );
                        }
                        //if( sdl3_input_event.gaxis.axis >= 0 && sdl3_input_event.gaxis.axis < gp_axes_count )
                        {
                            tempAxisValue = sdl3_input_event.gaxis.value / gp_deadzone;
                            //Less than the dead zone
                            if( tempAxisValue < -1.f )
                            {
                                tempAxisValue = -1.f;
                            }
                            //Right of dead zone
                            else if( tempAxisValue > 1.f )
                            {
                                tempAxisValue =  1.f;
                            }
                            tempController->axes_value[sdl3_input_event.gaxis.axis] = tempAxisValue;
                        }
                    }
                break;

                // grab symbol keys
                case SDL_EVENT_KEY_DOWN:
                    input_received = true;
                    kb_input_received = true;
                    //handle_modifers( sdl3_input_event.key->keysym.mod );
                    if( sdl3_input_event.key.key == SDLK_BACKSPACE)
                    {
                        kb_backspace_pressed = true;
                        kb_button_down[kb_backspace] = true;
                        kb_button_pressed[kb_backspace] = true;
                    }
                    else if( sdl3_input_event.key.key == SDLK_LSHIFT || sdl3_input_event.key.key == SDLK_RSHIFT)
                    {
                        kb_shift_pressed = true;
                        kb_button_down[kb_shift] = true;
                        kb_button_pressed[kb_shift] = true;
                    }
                    else if( sdl3_input_event.key.scancode==SDL_SCANCODE_LCTRL || sdl3_input_event.key.scancode==SDL_SCANCODE_RCTRL)
                    {
                        kb_button_down[kb_ctrl] = true;
                        kb_button_pressed[kb_ctrl] = true;
                    }
                    else if( sdl3_input_event.key.scancode==SDL_SCANCODE_LALT || sdl3_input_event.key.scancode==SDL_SCANCODE_RALT)
                    {
                        kb_button_down[kb_alt] = true;
                        kb_button_pressed[kb_alt] = true;
                    }
                    else
                    {
                        for ( int key=0; key<kb_button_count; key++)
                        {
                            if (sdl3_input_event.key.key == kb_binding[key] || sdl3_input_event.key.key == kb_binding_alt[key])
                            {
                                kb_button_down[key] = true;
                                kb_button_pressed[key] = true;
                            }
                        }
                    }
                break;

                case SDL_EVENT_KEY_UP:
                    input_received = true;
                    kb_input_received = true;
                    if( sdl3_input_event.key.scancode==SDL_SCANCODE_LCTRL || sdl3_input_event.key.scancode==SDL_SCANCODE_RCTRL)
                    {
                        kb_button_down[kb_ctrl] = false;
                        kb_button_pressed[kb_ctrl] = false;
                        kb_button_locked[kb_ctrl] = false;
                    }
                    else if( sdl3_input_event.key.scancode==SDL_SCANCODE_LALT || sdl3_input_event.key.scancode==SDL_SCANCODE_RALT)
                    {
                        kb_button_down[kb_alt] = false;
                        kb_button_pressed[kb_alt] = false;
                        kb_button_locked[kb_alt] = true;
                    }
                    else if( sdl3_input_event.key.key == SDLK_LSHIFT || sdl3_input_event.key.key == SDLK_RSHIFT)
                    {
                        kb_shift_pressed = false;
                        kb_button_down[kb_shift] = false;
                        kb_button_pressed[kb_shift] = false;
                        kb_button_locked[kb_shift] = true;
                    }
                    else if( sdl3_input_event.key.key == SDLK_BACKSPACE)
                    {
                        kb_backspace_pressed = false;
                        kb_button_down[kb_backspace] = false;
                        kb_button_pressed[kb_backspace] = false;
                        kb_button_locked[kb_shift] = true;
                    }
                    else
                    {
                        for (int key=0; key<kb_button_count; key++)
                        {
                            if (sdl3_input_event.key.key == kb_binding[key] || sdl3_input_event.key.key == kb_binding_alt[key])
                            {
                                kb_button_down[key] = false;
                                kb_button_pressed[key] = false;
                                //released[key] = true;
                                kb_button_locked[key] = false;
                            }
                        }
                    }
                    kb_last_button = sdl3_input_event.key.key;
                break;

                case SDL_EVENT_TEXT_INPUT:
                    //Not copy or pasting
                    //if( !( ( sdl3_input_event.text.text[ 0 ] == 'c' || sdl3_input_event.text.text[ 0 ] == 'C' ) && ( sdl3_input_event.text.text[ 0 ] == 'v' || sdl3_input_event.text.text[ 0 ] == 'V' ) && SDL_GetModState() & SDL_KMOD_CTRL ) )
                {
                    //Append character
                    inputted_keys= sdl3_input_event.text.text;
                    input_received = true;
                    kb_input_received = true;
                }
                break;

                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    input_received = true;
                    kb_input_received = true;
                    switch(sdl3_input_event.button.button)
                    {
                        case SDL_BUTTON_LEFT:
                            mouse_down_button[0] = 1;
                            mouse_clicked_button[0] = sdl3_input_event.button.clicks;
                            mouse_released_button[0] = false;
                        break;

                        case SDL_BUTTON_RIGHT:
                            mouse_down_button[1] = 1;
                            mouse_clicked_button[1] = sdl3_input_event.button.clicks;
                            mouse_released_button[1] = false;
                        break;

                        case SDL_BUTTON_MIDDLE:
                            mouse_down_button[2] = 1;
                            mouse_clicked_button[2] = sdl3_input_event.button.clicks;
                            mouse_released_button[2] = false;
                        break;

                        default:

                        break;
                    }
                break;

                case SDL_EVENT_MOUSE_BUTTON_UP:
                    input_received = true;
                    kb_input_received = false;
                    switch(sdl3_input_event.button.button)
                    {
                        case SDL_BUTTON_LEFT:
                            mouse_down_button[0] = false;
                            mouse_pressed_button[0] = false;
                            //mouse_released_button[0] = true;
                        break;
                        case SDL_BUTTON_RIGHT:
                            mouse_down_button[1] = false;
                            mouse_pressed_button[1] = false;
                            //mouse_released_button[1] = true;
                        break;
                        case SDL_BUTTON_MIDDLE:
                            mouse_down_button[2] = false;
                            mouse_pressed_button[2] = false;
                            //mouse_released_button[2] = true;
                        break;
                        case SDL_BUTTON_X1:
                            mouse_down_button[3] = false;
                            mouse_pressed_button[3] = false;
                            //mouse_released_button[3] = true;
                        break;
                        case SDL_BUTTON_X2:
                            mouse_down_button[4] = false;
                            mouse_pressed_button[4] = false;
                            //mouse_released_button[4] = true;
                        break;
                        default:

                        break;
                    }
                break;

                case SDL_EVENT_MOUSE_WHEEL:
                    input_received = true;
                    kb_input_received = true;
                    mouse_wheel_received = true;
                    if( mouse_scroll_inverted )
                    {
                        if( sdl3_input_event.wheel.integer_x > 0)
                        {
                            mouse_scrolling_left = true;
                        }
                        else if( sdl3_input_event.wheel.integer_x < 0)
                        {
                            mouse_scrolling_right = true;
                        }

                        if( sdl3_input_event.wheel.integer_y > 0)
                        {
                            mouse_scrolling_down = true;
                        }
                        else if( sdl3_input_event.wheel.integer_y < 0)
                        {
                            mouse_scrolling_up = true;
                        }
                    }
                    else
                    {
                        if( sdl3_input_event.wheel.integer_x > 0)
                        {
                            mouse_scrolling_right = true;
                        }
                        else if( sdl3_input_event.wheel.integer_x < 0)
                        {
                            mouse_scrolling_left = true;
                        }

                        if( sdl3_input_event.wheel.integer_y > 0)
                        {
                            mouse_scrolling_up = true;
                        }
                        else if( sdl3_input_event.wheel.integer_y < 0)
                        {
                            mouse_scrolling_down = true;
                        }
                    }
                break;

                default:
                break;
                };
        }

        //remove disconnected game controllers
        if( (int)removeControllerList.size() > 0 )
        {
            for( int i = (int)removeControllerList.size() - 1; i >= 0; i-- )
            {
                gamepad_disconnect( removeControllerList[i] );
            }
        }

        //Adds new connected controllers
        if( (int)addControllerList.size() > 0 )
        {

            for( int i = 0; i < (int)addControllerList.size(); i++ )
            {
                //gamepad_setup( addControllerList[i], true);
            }
            gamepad_detect_all();
        }

        float mouse_x = 0, mouse_y = 0;
        SDL_GetMouseState( &mouse_x, &mouse_y );
        mouse_position_x = (int)mouse_x;
        mouse_position_y = (int)mouse_y;

        handle_input_end( dump_event, is_embedded );
    }

    void input_manager_sdl3::key_bind_qwerty()
    {
        kb_binding[kb_esc] = SDLK_ESCAPE;
        kb_binding[kb_enter] = SDLK_RETURN;
        kb_binding[kb_up] = SDLK_UP;
        kb_binding[kb_down] = SDLK_DOWN;
        kb_binding[kb_left] = SDLK_LEFT;
        kb_binding[kb_right] = SDLK_RIGHT;
        kb_binding[kb_space] = kb_binding_alt[kb_space] = SDLK_SPACE;
        kb_binding[kb_page_down] = kb_binding_alt[kb_page_down] = SDLK_PAGEDOWN;
        kb_binding[kb_page_up] = kb_binding_alt[kb_page_up] = SDLK_PAGEUP;
        kb_binding[kb_a] = kb_binding_alt[kb_a] = SDLK_A;
        kb_binding[kb_b] = kb_binding_alt[kb_b] = SDLK_B;
        kb_binding[kb_c] = kb_binding_alt[kb_c] = SDLK_C;
        kb_binding[kb_d] = kb_binding_alt[kb_d] = SDLK_D;
        kb_binding[kb_e] = kb_binding_alt[kb_e] = SDLK_E;
        kb_binding[kb_f] = kb_binding_alt[kb_f] = SDLK_F;
        kb_binding[kb_g] = kb_binding_alt[kb_g] = SDLK_G;
        kb_binding[kb_h] = kb_binding_alt[kb_h] = SDLK_H;
        kb_binding[kb_i] = kb_binding_alt[kb_i] = SDLK_I;
        kb_binding[kb_j] = kb_binding_alt[kb_j] = SDLK_J;
        kb_binding[kb_k] = kb_binding_alt[kb_k] = SDLK_K;
        kb_binding[kb_l] = kb_binding_alt[kb_l] = SDLK_L;
        kb_binding[kb_m] = kb_binding_alt[kb_m] = SDLK_M;
        kb_binding[kb_n] = kb_binding_alt[kb_n] = SDLK_N;
        kb_binding[kb_o] = kb_binding_alt[kb_o] = SDLK_O;
        kb_binding[kb_p] = kb_binding_alt[kb_p] = SDLK_P;
        kb_binding[kb_q] = kb_binding_alt[kb_q] = SDLK_Q;
        kb_binding[kb_r] = kb_binding_alt[kb_r] = SDLK_R;
        kb_binding[kb_s] = kb_binding_alt[kb_s] = SDLK_S;
        kb_binding[kb_t] = kb_binding_alt[kb_t] = SDLK_T;
        kb_binding[kb_u] = kb_binding_alt[kb_u] = SDLK_U;
        kb_binding[kb_v] = kb_binding_alt[kb_v] = SDLK_V;
        kb_binding[kb_w] = kb_binding_alt[kb_w] = SDLK_W;
        kb_binding[kb_x] = kb_binding_alt[kb_x] = SDLK_X;
        kb_binding[kb_y] = kb_binding_alt[kb_y] = SDLK_Y;
        kb_binding[kb_z] = kb_binding_alt[kb_z] = SDLK_Z;
        kb_binding[kb_minus] = SDLK_MINUS;
        kb_binding_alt[kb_minus] = SDLK_UNDERSCORE;
        kb_binding[kb_plus] = SDLK_EQUALS;
        kb_binding_alt[kb_plus] = SDLK_GRAVE;

        kb_binding_alt[kb_esc] = SDLK_ESCAPE;
        kb_binding_alt[kb_enter] = SDLK_RETURN2;

        kb_binding_alt[kb_up] = SDLK_UP;
        kb_binding_alt[kb_down] = SDLK_DOWN;
        kb_binding_alt[kb_left] = SDLK_LEFT;
        kb_binding_alt[kb_right] = SDLK_RIGHT;

        kb_binding[kb_1] = kb_binding_alt[kb_1] = SDLK_1;
        kb_binding[kb_2] = kb_binding_alt[kb_2] = SDLK_2;
        kb_binding[kb_3] = kb_binding_alt[kb_3] = SDLK_3;
        kb_binding[kb_4] = kb_binding_alt[kb_4] = SDLK_4;
        kb_binding[kb_5] = kb_binding_alt[kb_5] = SDLK_5;
        kb_binding[kb_6] = kb_binding_alt[kb_6] = SDLK_6;
        kb_binding[kb_7] = kb_binding_alt[kb_7] = SDLK_7;
        kb_binding[kb_8] = kb_binding_alt[kb_8] = SDLK_8;
        kb_binding[kb_9] = kb_binding_alt[kb_9] = SDLK_9;
        kb_binding[kb_0] = kb_binding_alt[kb_0] = SDLK_0;

        //
        kb_binding[kb_f1] = kb_binding_alt[kb_f1] = SDLK_F1;
        kb_binding[kb_f2] = kb_binding_alt[kb_f2] = SDLK_F2;
        kb_binding[kb_f3] = kb_binding_alt[kb_f3] = SDLK_F3;
        kb_binding[kb_f4] = kb_binding_alt[kb_f4] = SDLK_F4;
        kb_binding[kb_f5] = kb_binding_alt[kb_f5] = SDLK_F5;
        kb_binding[kb_f6] = kb_binding_alt[kb_f6] = SDLK_F6;
        kb_binding[kb_f7] = kb_binding_alt[kb_f7] = SDLK_F7;
        kb_binding[kb_f8] = kb_binding_alt[kb_f8] = SDLK_F8;
        kb_binding[kb_f9] = kb_binding_alt[kb_f9] = SDLK_F9;
        kb_binding[kb_f10] = kb_binding_alt[kb_f10] = SDLK_F10;
        kb_binding[kb_f11] = kb_binding_alt[kb_f11] = SDLK_F11;
        kb_binding[kb_f12] = kb_binding_alt[kb_f12] = SDLK_F12;
        kb_binding[kb_comma] = SDLK_LESS;
        kb_binding_alt[kb_comma] = SDLK_COMMA;
        kb_binding[kb_period]  = SDLK_GREATER;
        kb_binding_alt[kb_period] = SDLK_PERIOD;

        kb_binding[kb_alt] = SDLK_LALT;
        kb_binding_alt[kb_alt] = SDLK_RALT;
        kb_binding[kb_backspace] = SDLK_BACKSPACE;
        kb_binding_alt[kb_backspace] = -1;

        kb_binding[kb_ctrl] = SDLK_LCTRL;
        kb_binding_alt[kb_ctrl] = SDLK_RCTRL;
        kb_binding[kb_shift] = SDLK_LSHIFT;
        kb_binding_alt[kb_shift] = SDLK_RSHIFT;
        kb_binding[kb_delete] = SDLK_DELETE;
        kb_binding_alt[kb_delete] = SDLK_DELETE;
        kb_binding[kb_delete] = SDLK_PRINTSCREEN;
        kb_binding_alt[kb_delete] = SDLK_SYSREQ;

        kb_binding[kb_tab] = kb_binding_alt[kb_tab] = SDLK_TAB;
    }

    bool input_manager_sdl3::load_input_settings(std::string file_path )
    {
        return input_manager_base::load_input_settings( file_path );
    }

    bool init_sdl3_input_system()
    {
        error_log->report("Starting SDL input system...");
        if( input != NULL )
        {
            delete input;
            input = NULL;
        }
        input = new input_manager_sdl3();
        error_log->report("Input swapped from base to sdl class...");
        return true;
    }

    void quit_sdl3_input_system()
    {
        if( input != NULL && input->get_type() == "sdl")
        {
            delete input;
            input = new input_manager_base();
        }
    }

}
