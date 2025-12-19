/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

static void avoid_crash_tower(aircraft_t *other, aircraft_t *current,
    tower_list_t *towers)
{
    if (check_aircraft_collision(current, other) &&
        !is_in_tower_area(current, towers) &&
        !is_in_tower_area(other, towers)) {
        current->destroyed = 1;
        other->destroyed = 1;
    }
}

static void ckeck_with_all_aircraft(aircraft_t *other, aircraft_t *current,
    tower_list_t *towers)
{
    while (other != NULL) {
        if (!other->destroyed && !other->landed &&
            other->delay <= 0) {
            avoid_crash_tower(other, current, towers);
        }
        other = other->next;
    }
}

static void check_collisions(aircraft_list_t *aircrafts,
    tower_list_t *towers)
{
    aircraft_t *current;
    aircraft_t *other;

    current = aircrafts->head;
    while (current != NULL) {
        if (!current->destroyed && !current->landed && current->delay <= 0) {
            other = current->next;
            ckeck_with_all_aircraft(other, current, towers);
        }
        current = current->next;
    }
}

static void update_all_aircrafts(aircraft_list_t *aircrafts,
    tower_list_t *towers, float delta_time)
{
    aircraft_t *current = aircrafts->head;

    while (current != NULL) {
        update_aircraft(current, delta_time);
        current = current->next;
    }
    check_collisions(aircrafts, towers);
}

static int all_aircrafts_done(aircraft_list_t *aircrafts)
{
    aircraft_t *current = aircrafts->head;

    if (!aircrafts || aircrafts->count == 0)
        return 1;
    while (current != NULL) {
        if (!current->destroyed && !current->landed)
            return 0;
        current = current->next;
    }
    return 1;
}

static int handle_event(sfRenderWindow *window, sfEvent event, int i)
{
    if (event.type == sfEvtClosed)
        sfRenderWindow_close(window);
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape)
        sfRenderWindow_close(window);
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyL) {
        if (i == 0)
            i = 1;
        else
            i = 0;
    }
    return i;
}

static int display_sprit_or_not(sfEvent event, int i)
{
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyS) {
        if (i == 0)
            i = 1;
        else
            i = 0;
    }
    return i;
}

static void test(sfRenderWindow *window, tower_list_t *towers,
    aircraft_list_t *aircrafts, float delta_time)
{
    sfRenderWindow_clear(window, sfBlack);
    update_all_aircrafts(aircrafts, towers, delta_time);
}

void game(sfRenderWindow *window, sfSprite *sprite,
    tower_list_t *towers, aircraft_list_t *aircrafts)
{
    sfEvent event;
    sfClock *clock = sfClock_create();
    float delta_time;
    int hitbox = 0;
    int sprite_d = 1;

    while (sfRenderWindow_isOpen(window)) {
        delta_time = sfTime_asSeconds(sfClock_restart(clock));
        while (sfRenderWindow_pollEvent(window, &event)) {
            hitbox = handle_event(window, event, hitbox);
            sprite_d = display_sprit_or_not(event, sprite_d);
        }
        if (all_aircrafts_done(aircrafts))
            break;
        test(window, towers, aircrafts, delta_time);
        sfRenderWindow_drawSprite(window, sprite, NULL);
        draw_towers(window, towers, sprite_d);
        draw_air(window, aircrafts, hitbox, sprite_d);
        sfRenderWindow_display(window);
    }
}

void destroy_all(sf_render_window_t *window, sfTexture *texture,
    sfSprite *sprite, sfImage *map)
{
    sfRenderWindow_destroy(window);
    sfTexture_destroy(texture);
    sfSprite_destroy(sprite);
    sfImage_destroy(map);
}
