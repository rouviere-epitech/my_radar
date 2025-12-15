/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

int main(int argc, char *argv[])
{
    char **array;

    if (argc != 2)
        return display_error();
    if (my_strcmp(argv[1], "-h") == 0)
        return display_usage();
    return game_screen(argv[1]);
}
