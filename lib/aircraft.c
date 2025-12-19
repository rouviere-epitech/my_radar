/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

static void update_aircraft_position(aircraft_t *aircraft)
{
    sfVector2f hitbox_pos = {aircraft->current_x - 10,
        aircraft->current_y - 10};
    sfVector2f sprite_pos = {aircraft->current_x,
        aircraft->current_y};

    if (aircraft->hitbox)
        sfRectangleShape_setPosition(aircraft->hitbox, hitbox_pos);
    if (aircraft->sprite)
        sfSprite_setPosition(aircraft->sprite, sprite_pos);
}

void update_aircraft(aircraft_t *aircraft, float delta_time)
{
    float dx;
    float dy;
    float step;

    if (aircraft->destroyed || aircraft->landed || aircraft->delay > 0) {
        aircraft->delay -= delta_time;
        return;
    }
    dx = aircraft->arrivee_x - aircraft->depart_x;
    dy = aircraft->arrivee_y - aircraft->depart_y;
    step = aircraft->speed * delta_time / sqrt(dx * dx + dy * dy);
    aircraft->progress += step;
    if (aircraft->progress >= 1.0f) {
        aircraft->progress = 1.0f;
        aircraft->landed = 1;
    }
    aircraft->current_x = aircraft->depart_x + dx * aircraft->progress;
    aircraft->current_y = aircraft->depart_y + dy * aircraft->progress;
    update_aircraft_position(aircraft);
}

static void display_sprite(aircraft_t *current, sf_render_window_t *window,
    int i, int j)
{
    if (current->sprite && j == 1)
        sfRenderWindow_drawSprite(window, current->sprite, NULL);
    if (current->hitbox && i == 1)
        sfRenderWindow_drawRectangleShape(window,
            current->hitbox, NULL);
}

void draw_air(sf_render_window_t *window, aircraft_list_t *list, int i, int j)
{
    aircraft_t *current = list->head;

    while (current != NULL) {
        if (!current->destroyed && !current->landed && current->delay <= 0)
            display_sprite(current, window, i, j);
        current = current->next;
    }
}

int check_aircraft_collision(aircraft_t *a1, aircraft_t *a2)
{
    float dx = a1->current_x - a2->current_x;
    float dy = a1->current_y - a2->current_y;
    float distance = sqrt(dx * dx + dy * dy);

    return (distance < 20.0f);
}

int is_in_tower_area(aircraft_t *aircraft, tower_list_t *towers)
{
    tower_t *current = towers->head;
    float dx;
    float dy;
    float distance;

    while (current != NULL) {
        dx = aircraft->current_x - current->x;
        dy = aircraft->current_y - current->y;
        distance = sqrt(dx * dx + dy * dy);
        if (distance <= current->radius)
            return 1;
        current = current->next;
    }
    return 0;
}

void destroy_aircraft_list(aircraft_list_t *list)
{
    aircraft_t *current;
    aircraft_t *next;
    const sfTexture *texture;

    if (!list)
        return;
    current = list->head;
    while (current != NULL) {
        next = current->next;
        if (current->hitbox)
            sfRectangleShape_destroy(current->hitbox);
        if (current->sprite) {
            texture = sfSprite_getTexture(current->sprite);
            sfTexture_destroy((sfTexture *)texture);
            sfSprite_destroy(current->sprite);
        }
        free(current);
        current = next;
    }
    free(list);
}
