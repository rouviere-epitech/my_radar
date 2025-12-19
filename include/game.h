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
void game(sfRenderWindow *window, sfSprite *sprite,
    tower_list_t *towers, aircraft_list_t *aircrafts);
sfTexture *background_create(void);
void free_lines(char **lines);
aircraft_list_t *parse_aircrafts_from_file(char *filepath);
void destroy_all(sf_render_window_t *window, sfTexture *texture,
    sfSprite *sprite, sfImage *map);
void rotate_aircraft_to_direction(aircraft_t *aircraft);
void update_aircraft_rotation(aircraft_t *aircraft);
#endif /* GAME */
