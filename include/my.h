/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#ifndef MY
    #define MY
    #include <SFML/Audio.h>
    #include <SFML/Graphics.h>
    #include <stdlib.h>
    #include <stdio.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <sys/stat.h>
    #include "structure.h"
    #include <math.h>
    #include "game.h"
int my_putstr(const char *str);
int my_put_nbr(int n);
int my_strlen(char const *str);
int display_usage(void);
int display_error(void);
int my_strcmp(char *s1, char *s2);
char **parse_file(char *str);
#endif /* MY */
