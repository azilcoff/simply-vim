#include "config-parser.h"
#include <SDL3/SDL.h>

#ifdef __linux__
    #include <sys/stat.h>
#else
    #ifdef _WIN32
        #include <windows.h>
    #endif
#endif

struct EditorConfig parse_config_file(const char* path)
{
    struct EditorConfig config = {0};

    #ifdef __linux__
        #include <stdio.h>
        FILE* file = fopen(path, "r");
        if (file == NULL)
        {
            SDL_Log("Couldn't open file %s", path);
            return config;
        }
        struct stat fstat;
        stat(path, &fstat);
        char buffer[fstat.st_size + 1];
        fread(buffer, fstat.st_size, 1, file);
        buffer[fstat.st_size] = '\0';
    #else
        #ifdef _WIN32
            HANDLE file_handle = CreateFile(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
            if (file_handle == INVALID_HANDLE_VALUE)
            {
                SDL_Log("Couldn't opwn file %s", path);
                return config;
            }
            LARGE_INTEGER filesize;
            GetFileSizeEx(file_handle, &filesize);
            char buffer[filesize.QuadPart + 1];
            DWORD bytes_read;
            ReadFile(file_handle, buffer, filesize.QuadPart, &bytes_read, NULL);
            buffer[filesize.QuadPart] = '\0';
        #endif
    #endif

    return config;
}
