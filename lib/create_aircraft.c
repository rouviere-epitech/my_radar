/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

static sfRectangleShape *create_hitbox(float x, float y)
{
    sfRectangleShape *hitbox = sfRectangleShape_create();
    sfVector2f size = {20, 20};
    sfVector2f position = {x - 10, y - 10};

    if (!hitbox)
        return NULL;
    sfRectangleShape_setSize(hitbox, size);
    sfRectangleShape_setFillColor(hitbox, sfTransparent);
    sfRectangleShape_setOutlineColor(hitbox, sfRed);
    sfRectangleShape_setOutlineThickness(hitbox, 1);
    sfRectangleShape_setPosition(hitbox, position);
    return hitbox;
}

static void setup_aircraft_sprite(aircraft_t *aircraft)
{
    sfTexture *texture = sfTexture_createFromFile("src/plane.png", NULL);
    sfVector2f scale;
    sfVector2f sprite_position;
    sfVector2u texture_size;

    if (!texture)
        return;
    texture_size = sfTexture_getSize(texture);
    aircraft->sprite = sfSprite_create();
    if (!aircraft->sprite)
        return sfTexture_destroy(texture);
    sfSprite_setTexture(aircraft->sprite, texture, sfTrue);
    sfSprite_setOrigin(aircraft->sprite,
        (sfVector2f){texture_size.x / 2.0f, texture_size.y / 2.0f});
    scale.x = 20.0f / texture_size.x;
    scale.y = 20.0f / texture_size.y;
    sfSprite_setScale(aircraft->sprite, scale);
    sprite_position.x = aircraft->current_x;
    sprite_position.y = aircraft->current_y;
    sfSprite_setPosition(aircraft->sprite, sprite_position);
}

aircraft_list_t *create_aircraft_list(void)
{
    aircraft_list_t *list = malloc(sizeof(aircraft_list_t));

    if (!list)
        return NULL;
    list->head = NULL;
    list->count = 0;
    return list;
}

aircraft_t *create_aircraft(char **tokens)
{
    aircraft_t *aircraft = malloc(sizeof(aircraft_t));

    aircraft->depart_x = my_atoi(tokens[1]);
    aircraft->depart_y = my_atoi(tokens[2]);
    aircraft->arrivee_x = my_atoi(tokens[3]);
    aircraft->arrivee_y = my_atoi(tokens[4]);
    aircraft->speed = my_atoi(tokens[5]);
    aircraft->delay = my_atoi(tokens[6]);
    aircraft->current_x = my_atoi(tokens[1]);
    aircraft->current_y = my_atoi(tokens[2]);
    aircraft->progress = 0.0f;
    aircraft->destroyed = 0;
    aircraft->landed = 0;
    aircraft->hitbox = create_hitbox(my_atoi(tokens[1]), my_atoi(tokens[2]));
    aircraft->sprite = NULL;
    aircraft->angle = 0.0f;
    setup_aircraft_sprite(aircraft);
    rotate_aircraft_to_direction(aircraft);
    aircraft->next = NULL;
    return aircraft;
}

int add_aircraft(aircraft_list_t *list, aircraft_t *aircraft)
{
    aircraft_t *current;

    if (!aircraft || !list)
        return 84;
    if (list->head == NULL) {
        list->head = aircraft;
    } else {
        current = list->head;
        while (current->next != NULL)
            current = current->next;
        current->next = aircraft;
    }
    list->count++;
    return 0;
}
