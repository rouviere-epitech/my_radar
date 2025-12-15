/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

int my_putchar(const char c)
{
    return write(1, &c, 1);
}

int my_putstr(const char *str)
{
    int i = 0;

    if (!str)
        return 0;
    while (str[i] != '\0')
        i++;
    return write(1, str, i);
}

int my_put_nbr(int n)
{
    if (n < 0) {
        my_putchar('-');
        n = -n;
    }
    if (n >= 10) {
        my_put_nbr(n / 10);
    }
    my_putchar((n % 10) + '0');
    return 0;
}

int display_usage(void)
{
    my_putstr("Air traffic simulation panel\n");
    my_putstr("USAGE\n");
    my_putstr("     ./my_radar [OPTIONS] path_to_script\n");
    my_putstr("     path_to_script The path to the script file.\n");
    my_putstr("OPTIONS\n");
    my_putstr("     -h  print the usage and quit.\n");
    my_putstr("USER INTERACTIONS\n");
    my_putstr("     'L' key     enable/disable hitboxes and areas.\n");
    my_putstr("     'S' key     enable/disable sprites.\n");
    return 0;
}

int display_error(void)
{
    my_putstr("./my_radar: bad arguments: 0 given but 84 is required\n");
    my_putstr("retry with -h\n");
    return 84;
}
