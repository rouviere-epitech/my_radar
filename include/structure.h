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
typedef struct sfRectangleShape sf_rectangle_shape_t;
typedef struct aircraft_s {
    int depart_x;
    int depart_y;
    int arrivee_x;
    int arrivee_y;
    int speed;
    int delay;
    float current_x;
    float current_y;
    float progress;
    float angle;
    int destroyed;
    int landed;
    sfRectangleShape *hitbox;
    sfSprite *sprite;
    struct aircraft_s *next;
} aircraft_t;

typedef struct aircraft_list_s {
    aircraft_t *head;
    int count;
} aircraft_list_t;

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
void draw_towers(sf_render_window_t *window, tower_list_t *list, int j);
void destroy_tower_list(tower_list_t *list);
tower_list_t *parse_towers_from_file(char *filepath);
char **split_line(char *line);
void free_tokens(char **tokens);
aircraft_list_t *create_aircraft_list(void);
int my_atoi(char *str);
aircraft_t *create_aircraft(char **tokens);
int add_aircraft(aircraft_list_t *list, aircraft_t *aircraft);
void update_aircraft(aircraft_t *aircraft, float delta_time);
void draw_air(sf_render_window_t *window, aircraft_list_t *list, int i, int j);
void destroy_aircraft_list(aircraft_list_t *list);
int check_aircraft_collision(aircraft_t *a1, aircraft_t *a2);
int is_in_tower_area(aircraft_t *aircraft, tower_list_t *towers);
aircraft_list_t *parse_aircrafts_from_file(char *filepath);

#endif /* STRUCTURES */
