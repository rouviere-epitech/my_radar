/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#ifndef GAME
    #define GAME
    #include "my.h"
int is_intersecting_circles(sfCircleShape *c1, sfCircleShape *c2);
sfCircleShape *create_circle(sfVector2f *position, float radius);
void move_circle(sfCircleShape *c1);
void color_circle(sfCircleShape *c1, sfCircleShape *c2);
int game_screen(char *filepath);
sfTexture *background_create(void);
void free_lines(char **lines);
#endif /* GAME */
