#include "config-loader.h"
#include <SDL3/SDL.h>
#include "config-values.h"
#include "defaults.h"

#ifdef __linux__
    #include <stdio.h>
    #include <sys/stat.h>
#else
    #ifdef _WIN32
        #include <windows.h>
    #endif
#endif

uint8_t background_red = CONFIG_BACKGROUND_RED_DEFAULT;
uint8_t background_green = CONFIG_BACKGROUND_GREEN_DEFAULT;
uint8_t background_blue = CONFIG_BACKGROUND_BLUE_DEFAULT;

char *font_family = CONFIG_FONT_FAMILY_DEFAULT;

bool parse_number(const char* key_name, const char* value_str, long *out);
bool parse_number_color(const char* key_name, const char* value_str, long *out);

bool load_config_file(const char* path)
{
    #ifdef __linux__
        FILE* file = fopen(path, "r");
        if (file == NULL)
        {
            SDL_Log("Couldn't open file %s", path);
            return false;
        }
        struct stat fstat;
        stat(path, &fstat);
        size_t filesize = (size_t)fstat.st_size;
        if (filesize == 0)
        {
                return true;
        }
        char buffer[filesize + 1];
        fread(buffer, fstat.st_size, 1, file);
    #else
        #ifdef _WIN32
            HANDLE file_handle = CreateFile(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
            if (file_handle == INVALID_HANDLE_VALUE)
            {
                SDL_Log("Couldn't open file %s", path);
                return false;
            }
            LARGE_INTEGER large_int;
            GetFileSizeEx(file_handle, &large_int);
            size_t filesize = (size_t)large_int.QuadPart;
            if (filesize == 0)
            {
                return true;
            }
            char buffer[filesize + 1];
            DWORD bytes_read;
            ReadFile(file_handle, buffer, filesize, &bytes_read, NULL);
            buffer[filesize] = '\0';
        #endif
    #endif
    buffer[filesize] = '\0';

    char copy[filesize + 1];
    SDL_strlcpy(copy, buffer, filesize);

    const char* delims = "\n\r= ";
    char *state = NULL;
    char *token = SDL_strtok_r(copy, delims, &state);

    size_t tokens_count = 0;

    while (token != NULL)
    {
        ++tokens_count;
        token = SDL_strtok_r(NULL, delims, &state);
    }

    if (tokens_count % 2 != 0)
    {
        SDL_Log("Error: unequal number of keys and values, check for stranded keys or values in the config file");
        return false;
    }
    if (tokens_count == 0)
    {
        return false;
    }

    char *tokens[tokens_count];
    SDL_strlcpy(copy, buffer, filesize);
    state = NULL;

    size_t token_number = 0;

    token = SDL_strtok_r(copy, delims, &state);
    tokens[token_number] = SDL_strdup(token);
    while (token != NULL)
    {
        token = SDL_strtok_r(NULL, delims, &state);
        if (token != NULL)
        {
            tokens[++token_number] = SDL_strdup(token);
        }
    }

    for (size_t i = 0; i < tokens_count; i++)
    {
        if (i % 2 == 0)
        {
            const char *key_name = tokens[i];
            if (SDL_strcmp(key_name, "background_red") == 0)
            {
                const char *value_str = tokens[i + 1];
                long out;
                if (!parse_number_color(key_name, value_str, &out))
                {
                    return false;
                }
                background_red = (uint8_t)out;
            }
            else if (SDL_strcmp(key_name, "background_green") == 0)
            {
                const char *value_str = tokens[i + 1];
                long out;
                if (!parse_number_color(key_name, value_str, &out))
                {
                    return false;
                }
                background_green = (uint8_t)out;
            }
            else if (SDL_strcmp(key_name, "background_blue") == 0)
            {
                const char *value_str = tokens[i + 1];
                long out;
                if (!parse_number_color(key_name, value_str, &out))
                {
                    return false;
                }
                background_blue = (uint8_t)out;
            }
        }
        SDL_free(tokens[i]);
    }
    return true;
}

bool parse_number(const char* key_name, const char* value_str, long *out)
{
    long value = SDL_strtol(value_str, NULL, 0);
    const size_t value_str_len = strlen(value_str);

    bool is_all_zeros = true;
    for (size_t i = 0; i < value_str_len; i++)
    {
        if (value_str[i] != '0')
        {
            is_all_zeros = false;
            break;
        }
    }
    if (value == 0 && !is_all_zeros)
    {
        SDL_Log("Error parsing number value of key %s: %s", key_name, value_str);
        return false;
    }

    *out = value;
    return true;
}

bool parse_number_color(const char* key_name, const char* value_str, long *out)
{
    long value = SDL_strtol(value_str, NULL, 0);
    const size_t value_str_len = strlen(value_str);

    bool is_all_zeros = true;
    for (size_t i = 0; i < value_str_len; i++)
    {
        if (value_str[i] != '0')
        {
            is_all_zeros = false;
            break;
        }
    }
    if (value == 0 && !is_all_zeros)
    {
        SDL_Log("Error parsing number value of key %s: %s", key_name, value_str);
        return false;
    }
    if (value > 255 || value < 0)
    {
        SDL_Log("Error: background_red is a color value and should be in the range of an unsigned byte (0 - 255)");
        return false;
    }

    *out = value;
    return true;
}
