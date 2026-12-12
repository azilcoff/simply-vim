#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#ifdef __linux__
    #include <linux/limits.h>
    #include <fontconfig/fontconfig.h>
#endif
#include "defaults.h"
#include "config-loader.h"
#include "config-values.h"

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

bool get_system_font_path(const char *name, char *out);

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("Simply Vim", "1.0", "com.azilcoff.simply-vim");

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    if (!TTF_Init())
    {
        SDL_Log("Couldn't initialize SDL_ttf: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    //SDL_SetHint(SDL_HINT_RENDER_DRIVER, "vulkan");

    if (!SDL_CreateWindowAndRenderer("Simply Vim", DEFAULT_WINDOW_WIDTH, DEFAULT_WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer))
    {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderVSync(renderer, 1);

    //SDL_Log("SDL_Renderer: %s", SDL_GetRendererName(renderer));
    char font_path[PATH_MAX];
    SDL_Log("path: %s", font_path);

    const char *path = "tmp/config.cfg";
    if (!load_config_file(path))
    {
        SDL_Log("Failed to parse config file %s, exiting", path);
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    SDL_SetRenderDrawColor(renderer, background_red, background_green, background_blue, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    TTF_Quit();
    #ifdef __linux__
        FcFini();
    #endif
}

bool get_system_font_path(const char *name, char *out)
{
    #ifdef __linux__
        FcConfig *conf = FcInitLoadConfigAndFonts();
        FcPattern *pattern = FcNameParse((FcChar8*)name);
        if (pattern == NULL)
        {
            SDL_Log("Failed to get fontconfig query");
            return false;
        }
        FcConfigSubstitute(conf, pattern, FcMatchPattern);
        FcConfigSetDefaultSubstitute(conf, pattern);

        FcFontSet *font_set = FcFontSetCreate();
        FcObjectSet *objects = FcObjectSetBuild(FC_FAMILY, FC_STYLE, FC_FILE, NULL);
        FcResult result;
        FcFontSet *font_patterns = FcFontSort(conf, pattern, FcTrue, NULL, &result);
        if (font_patterns == NULL || font_patterns->nfont == 0)
        {
            SDL_Log("Fontconfig could not find ANY fonts on the system");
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
            FcPattern* font;
            font = FcPatternFilter(font_set->fonts[0], objects);
            FcPatternGet(font, FC_FILE, 0, &value);
            const char *font_path = value.u.f;
            SDL_strlcpy(out, font_path, PATH_MAX);
            FcPatternDestroy(font);
        }
        FcFontSetDestroy(font_set);
        if (objects != NULL)
        {
            FcObjectSetDestroy(objects);
        }
        return true;
    #endif
}
