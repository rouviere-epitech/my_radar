/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#ifndef STRUCTURES
    #define STRUCTURES
    #include "my.h"

typedef struct sfCircleShape sf_circle_shape_t;
typedef struct sfRenderWindow sf_render_window_t;

typedef struct tower_s {
    int x;
    int y;
    int radius;
    sfCircleShape *circle;
    sfSprite *sprite;
    struct tower_s *next;
} tower_t;

typedef struct tower_list_s {
    tower_t *head;
    int count;
} tower_list_t;


tower_list_t *create_tower_list(void);
tower_t *create_tower(int x, int y, int radius);
int add_tower(tower_list_t *list, int x, int y, int radius);
void draw_towers(sf_render_window_t *window, tower_list_t *list);
void destroy_tower_list(tower_list_t *list);


tower_list_t *parse_towers_from_file(char *filepath);

#endif /* STRUCTURES */
