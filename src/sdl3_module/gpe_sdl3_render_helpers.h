/*
gpe_sdl3_render_helpers.h
This file is part of:
GAME PENCIL ENGINE
https://www.pawbyte.com/gamepencilengine

SDL3's renderer takes floating point rectangles, and vertex colors run from 0 to 1.
The engine works in integer pixels and 0-255 colors, so these helpers convert at the call site.

SDL3 port by x3ek (https://github.com/x3ek), 2026-12-23
*/

#ifndef gpe_sdl3_render_helpers_h
#define gpe_sdl3_render_helpers_h

#include <SDL3/SDL.h>

namespace gpe
{
    inline const SDL_FRect * to_sdl3_frect( const SDL_Rect * rect, SDL_FRect * storage )
    {
        if( rect == NULL )
        {
            return NULL;
        }
        SDL_RectToFRect( rect, storage );
        return storage;
    }

    inline bool sdl3_render_texture( SDL_Renderer * renderer, SDL_Texture * texture, const SDL_Rect * src, const SDL_Rect * dst )
    {
        SDL_FRect f_src, f_dst;
        return SDL_RenderTexture( renderer, texture, to_sdl3_frect( src, &f_src ), to_sdl3_frect( dst, &f_dst ) );
    }

    inline bool sdl3_render_texture_rotated( SDL_Renderer * renderer, SDL_Texture * texture, const SDL_Rect * src, const SDL_Rect * dst, double angle, const SDL_Point * center, SDL_FlipMode flip )
    {
        SDL_FRect f_src, f_dst;
        SDL_FPoint f_center;
        if( center != NULL )
        {
            f_center.x = (float)center->x;
            f_center.y = (float)center->y;
        }
        return SDL_RenderTextureRotated( renderer, texture, to_sdl3_frect( src, &f_src ), to_sdl3_frect( dst, &f_dst ), angle, center != NULL ? &f_center : NULL, flip );
    }

    inline bool sdl3_render_rect( SDL_Renderer * renderer, const SDL_Rect * rect )
    {
        SDL_FRect f_rect;
        return SDL_RenderRect( renderer, to_sdl3_frect( rect, &f_rect ) );
    }

    inline bool sdl3_render_fill_rect( SDL_Renderer * renderer, const SDL_Rect * rect )
    {
        SDL_FRect f_rect;
        return SDL_RenderFillRect( renderer, to_sdl3_frect( rect, &f_rect ) );
    }

    inline bool sdl3_get_texture_size( SDL_Texture * texture, int * w, int * h )
    {
        float f_w = 0, f_h = 0;
        if( !SDL_GetTextureSize( texture, &f_w, &f_h ) )
        {
            return false;
        }
        *w = (int)f_w;
        *h = (int)f_h;
        return true;
    }
}

#endif //gpe_sdl3_render_helpers_h
