#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    char *font_family;

    int initial_window_width;
    int initial_window_height;

    uint8_t background_red;
    uint8_t background_green;
    uint8_t background_blue;
} Config;

extern Config configuration;

void load_config_default_values();

bool load_config_file(const char* path);

#endif
