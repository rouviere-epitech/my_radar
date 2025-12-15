/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

static int my_atoi(char *str)
{
    int result = 0;
    int sign = 1;
    int i = 0;

    if (str[0] == '-') {
        sign = -1;
        i = 1;
    }
    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return result * sign;
}

static void copy_token(char *dest, char *src, int start, int len)
{
    for (int j = 0; j < len; j++)
        dest[j] = src[start + j];
    dest[len] = '\0';
}

static int skip_spaces(char *line, int i)
{
    while (line[i] == ' ' || line[i] == '\t')
        i++;
    return i;
}

static int get_token_length(char *line, int i)
{
    int len = 0;

    while (line[i] != ' ' && line[i] != '\t' && line[i] != '\0') {
        len++;
        i++;
    }
    return len;
}

static int fill_tokens(char **tokens, char *line)
{
    int i = 0;
    int token_count = 0;
    int len = 0;

    while (line[i] != '\0') {
        i = skip_spaces(line, i);
        len = get_token_length(line, i);
        if (len <= 0)
            continue;
        tokens[token_count] = malloc(sizeof(char) * (len + 1));
        if (!tokens[token_count])
            return -1;
        copy_token(tokens[token_count], line, i, len);
        token_count++;
        i += len;
    }
    tokens[token_count] = NULL;
    return 0;
}

static char **split_line(char *line)
{
    char **tokens = malloc(sizeof(char *) * 10);

    if (!tokens)
        return NULL;
    if (fill_tokens(tokens, line) == -1) {
        free(tokens);
        return NULL;
    }
    return tokens;
}

static void free_tokens(char **tokens)
{
    if (!tokens)
        return;
    for (int i = 0; tokens[i]; i++)
        free(tokens[i]);
    free(tokens);
}

static int parse_tower_line(char *line, tower_list_t *list)
{
    char **tokens = split_line(line);

    if (!tokens)
        return 84;
    if (!tokens[0] || !tokens[1] || !tokens[2] || !tokens[3]) {
        free_tokens(tokens);
        return 84;
    }
    if (tokens[0][0] != 'T' || tokens[0][1] != '\0') {
        free_tokens(tokens);
        return 84;
    }
    add_tower(list,
        my_atoi(tokens[1]),
        my_atoi(tokens[2]),
        my_atoi(tokens[3]));
    free_tokens(tokens);
    return 0;
}

void free_lines(char **lines)
{
    if (!lines)
        return;
    for (int i = 0; lines[i]; i++)
        free(lines[i]);
    free(lines);
}

tower_list_t *parse_towers_from_file(char *filepath)
{
    tower_list_t *list = create_tower_list();
    char **lines = parse_file(filepath);

    if (!list || !lines) {
        if (list)
            destroy_tower_list(list);
        if (lines)
            free_lines(lines);
        return NULL;
    }
    for (int i = 0; lines[i]; i++) {
        if (lines[i][0] == 'T' &&
            parse_tower_line(lines[i], list) == 84) {
            destroy_tower_list(list);
            free_lines(lines);
            return NULL;
        }
    }
    free_lines(lines);
    return list;
}
