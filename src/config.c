#include "config.h"
#include <SDL3/SDL.h>
#include <stddef.h>
#include "inih/ini.h"

Config configuration = {0};

#ifdef __linux__
    #include <stdio.h>
    #include <sys/stat.h>
#else
    #ifdef _WIN32
        #include <windows.h>
    #endif
#endif

static int handler(void* user, const char* section, const char* name, const char* value, const int line_number)
{
    if (SDL_strcmp(section, "Appearance") == 0)
    {
        if (SDL_strcmp(name, "background_red") == 0)
        {
            configuration.background_red = (uint8_t)SDL_atoi(value);
        }
        else if (SDL_strcmp(name, "background_green") == 0)
        {
            configuration.background_green = (uint8_t)SDL_atoi(value);
        }
        else if (SDL_strcmp(name, "background_green") == 0)
        {
            configuration.background_green = (uint8_t)SDL_atoi(value);
        }
        else if (SDL_strcmp(name, "background_blue") == 0)
        {
            configuration.background_blue = (uint8_t)SDL_atoi(value);
        }
        else if (SDL_strcmp(name, "font_family") == 0)
        {
            SDL_free(configuration.font_family);
            configuration.font_family = SDL_strdup(value);
        }
        else
        {
            SDL_Log("Warning: line %d - unknown property name: %s", line_number, name);
        }
    }
    else if (SDL_strcmp(section, "System") == 0)
    {
        if (SDL_strcmp(name, "initial_window_width") == 0)
        {
            configuration.initial_window_width = SDL_atoi(value);
        }
        else if (SDL_strcmp(name, "initial_window_height") == 0)
        {
            configuration.initial_window_height = SDL_atoi(value);
        }
    }
    else
    {
        SDL_Log("Warning: line %d - unknown section name: %s", line_number, section);
    }
    return 0;
};

void load_config_default_values()
{
    #ifdef __linux__

    configuration.font_family = SDL_strdup("JetBrains Mono");

    #else

    #ifdef _WIN32

    configuration.font_family = SDL_strdup("Cascadia Code");

    #endif

    #endif

    configuration.initial_window_width = 1100;
    configuration.initial_window_height = 800;

    configuration.background_red = 23;
    configuration.background_green = 23;
    configuration.background_blue = 23;
};

bool load_config_file(const char *path)
{
    if (ini_parse(path, handler, NULL) < 0)
    {
        return false;
    }
    return true;
}

void destroy_config()
{
    SDL_free(configuration.font_family);
}
