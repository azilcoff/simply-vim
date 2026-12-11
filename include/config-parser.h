#ifndef CONFIG_PARSER_H
#define CONFIG_PARSER_H


struct EditorConfig
{
    char **keys;
    void *values;
};

struct EditorConfig parse_config_file(const char* path);

#endif
