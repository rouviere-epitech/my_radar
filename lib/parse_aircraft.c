/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

static int parse_aircraft_line(char *line, aircraft_list_t *list)
{
    char **tokens = split_line(line);
    aircraft_t *aircraft;

    if (!tokens)
        return 84;
    if (!tokens[0] || !tokens[1] || !tokens[2] ||
        !tokens[3] || !tokens[4] || !tokens[5]) {
        free_tokens(tokens);
        return 84;
    }
    aircraft = create_aircraft(tokens);
    if (!aircraft) {
        free_tokens(tokens);
        return 84;
    }
    add_aircraft(list, aircraft);
    free_tokens(tokens);
    return 0;
}

aircraft_list_t *parse_aircrafts_from_file(char *filepath)
{
    aircraft_list_t *list = create_aircraft_list();
    char **lines = parse_file(filepath);

    if (!list || !lines) {
        if (list)
            destroy_aircraft_list(list);
        if (lines)
            free_lines(lines);
        return NULL;
    }
    for (int i = 0; lines[i]; i++) {
        if (lines[i][0] == 'A' &&
            parse_aircraft_line(lines[i], list) == 84) {
            destroy_aircraft_list(list);
            free_lines(lines);
            return NULL;
        }
    }
    free_lines(lines);
    return list;
}
