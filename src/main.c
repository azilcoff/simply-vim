#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "config.h"
//#include "font-loader.h"

#ifdef __linux__
    #include <fontconfig/fontconfig.h>
#endif

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
//static TTF_Font *font = NULL;
//static SDL_Texture *texture = NULL;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    load_config_default_values();

    const char *path = "tmp/config.ini";
    if (!load_config_file(path))
    {
        SDL_Log("Failed to parse config file %s, exiting", path);
        return SDL_APP_FAILURE;
    }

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

    if (!SDL_CreateWindowAndRenderer("Simply Vim", configuration.initial_window_width, configuration.initial_window_height, SDL_WINDOW_RESIZABLE, &window, &renderer))
    {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderVSync(renderer, 1);

    //SDL_Log("SDL_Renderer: %s", SDL_GetRendererName(renderer));

    /*
    if (!load_font(window, &font, configuration.font_family, 32.0f))
    {
        SDL_Log("Failed to load font");
        return SDL_APP_FAILURE;
    }

    const char* text = "Impact Font";

    SDL_Surface *surface = TTF_RenderText_Blended(font, text, 0, (SDL_Color){ 255, 255, 255, SDL_ALPHA_OPAQUE });
    if (surface == NULL)
    {
        SDL_Log("Couldn't render text surface from font: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL)
    {
        SDL_Log("Couldn't create texture from surface: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_DestroySurface(surface);
    */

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
    SDL_SetRenderDrawColor(renderer, configuration.background_red, configuration.background_green, configuration.background_blue, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);

    /*
    const SDL_FRect dstrect = { 0.0f, 0.0f, (float)texture->w, (float)texture->h };
    SDL_RenderTexture(renderer, texture, NULL, &dstrect);
    */

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    /*
    SDL_DestroyTexture(texture);
    TTF_CloseFont(font);
    */
    TTF_Quit();
    #ifdef __linux__
        FcFini();
    #endif
}
