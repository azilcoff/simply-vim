#include "font-loader.h"
#include <SDL3/SDL.h>

#ifdef __linux__

#include <linux/limits.h>
#include <fontconfig/fontconfig.h>

#else
#ifdef _WIN32

#include <windows.h>

#endif
#endif

bool load_font(SDL_Window *window, TTF_Font **font, const char *font_family, const float font_size_pt)
{
    #ifdef __linux__

    FcConfig *conf = FcInitLoadConfigAndFonts();
    FcPattern *pattern = FcNameParse((FcChar8*)font_family);
    if (pattern == NULL)
    {
        SDL_Log("Failed to get fontconfig query");
        return false;
    }
    FcConfigSubstitute(conf, pattern, FcMatchPattern);
    FcConfigSetDefaultSubstitute(conf, pattern);

    FcFontSet *font_set = FcFontSetCreate();
    FcObjectSet *objects = FcObjectSetBuild(FC_FILE, NULL);
    FcResult result;
    FcFontSet *font_patterns = FcFontSort(conf, pattern, FcTrue, NULL, &result);
    if (font_patterns == NULL || font_patterns->nfont == 0)
    {
        SDL_Log("Fontconfig could not find any fonts on the system");
        return false;
    }
    FcPattern *font_pattern = FcFontRenderPrepare(conf, pattern, font_patterns->fonts[0]);
    if (font_pattern == NULL)
    {
        SDL_Log("Couldn't prepare matched font for loading");
        return false;
    }
    FcFontSetAdd(font_set, font_pattern);

    FcFontSetDestroy(font_patterns);
    FcPatternDestroy(pattern);

    if (font_set == NULL)
    {
        SDL_Log("Couldn't obtain font set");
        return false;
    }
    if (font_set->nfont > 0)
    {
        FcValue value;
        FcPattern* font_pattern2;
        font_pattern2 = FcPatternFilter(font_set->fonts[0], objects);
        FcPatternGet(font_pattern2, FC_FILE, 0, &value);
        const char *font_path = value.u.f;
        *font = TTF_OpenFont(font_path, font_size_pt);
        FcPatternDestroy(font_pattern2);
    }
    FcFontSetDestroy(font_set);
    if (objects != NULL)
    {
        FcObjectSetDestroy(objects);
    }

    #else
    #ifdef _WIN32

    SDL_PropertiesID props = SDL_GetWindowProperties(window);
    if (props == 0)
    {
        SDL_Log("Couldn't get SDL window props: %s", SDL_GetError());
        return false;
    }
    HDC hdc = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HDC_POINTER, NULL);
    if (hdc == NULL)
    {
        SDL_Log("Couldn't get hdc window property: %s", SDL_GetError());
        return false;
    }
    HFONT hfont = CreateFontA(0, 0, 0, 0, FW_DONTCARE, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, font_family);
    HGDIOBJ res = SelectObject(hdc, hfont);
    if (res == NULL || res == HGDI_ERROR)
    {
        SDL_Log("Error selecting object");
        return false;
    }
    DWORD buffer_size = GetFontData(hdc, 0, 0, NULL, 0);
    if (buffer_size == GDI_ERROR)
    {
        SDL_Log("Error getting font data size");
        return false;
    }
    uint8_t buffer[buffer_size];
    if (GetFontData(hdc, 0, 0, buffer, buffer_size) == GDI_ERROR)
    {
        SDL_Log("Error getting font data");
        return false;
    }
    SDL_IOStream *src = SDL_IOFromConstMem(buffer, buffer_size);
    if (src == NULL)
    {
        SDL_Log("Couldn't get IO stream from font data: %s", SDL_GetError());
        return false;
    }

    *font = TTF_OpenFontIO(src, true, font_size_pt);

    #endif
    #endif

    if (*font == NULL)
    {
        SDL_Log("Couldn't open font: %s", SDL_GetError());
        return false;
    }
    return true;
}
