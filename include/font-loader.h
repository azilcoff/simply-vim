#ifndef FONT_LOADER_H
#define FONT_LOADER_H

#include <SDL3_ttf/SDL_ttf.h>
#include <stdbool.h>

bool load_font(SDL_Window *window, TTF_Font **font, const char* font_family, const float font_size_pt);

#endif
