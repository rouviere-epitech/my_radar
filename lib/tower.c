/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

tower_list_t *create_tower_list(void)
{
    tower_list_t *list = malloc(sizeof(tower_list_t));

    if (!list)
        return NULL;
    list->head = NULL;
    list->count = 0;
    return list;
}

static void setup_tower_sprite(tower_t *tower, int x, int y, int radius)
{
    sfTexture *texture = sfTexture_createFromFile("src/tower.png", NULL);
    sfVector2f scale;
    sfVector2f sprite_position;
    sfVector2u texture_size;

    if (!texture)
        return;
    texture_size = sfTexture_getSize(texture);
    tower->sprite = sfSprite_create();
    if (!tower->sprite) {
        sfTexture_destroy(texture);
        return;
    }
    sfSprite_setTexture(tower->sprite, texture, sfTrue);
    scale.x = 20 * 2.0f / texture_size.x;
    scale.y = 20 * 2.0f / texture_size.y;
    sfSprite_setScale(tower->sprite, scale);
    sprite_position.x = x - texture_size.x * scale.x / 2.0f;
    sprite_position.y = y - texture_size.y * scale.y / 2.0f;
    sfSprite_setPosition(tower->sprite, sprite_position);
}

tower_t *create_tower(int x, int y, int radius)
{
    tower_t *tower = malloc(sizeof(tower_t));
    sfVector2f position = {x - radius, y - radius};

    if (!tower)
        return NULL;
    tower->x = x;
    tower->y = y;
    tower->radius = radius;
    tower->circle = create_circle(&position, radius);
    tower->sprite = NULL;
    setup_tower_sprite(tower, x, y, radius);
    tower->next = NULL;
    return tower;
}

int add_tower(tower_list_t *list, int x, int y, int radius)
{
    tower_t *new_tower = create_tower(x, y, radius);
    tower_t *current;

    if (!new_tower || !list)
        return 84;
    if (list->head == NULL) {
        list->head = new_tower;
    } else {
        current = list->head;
        while (current->next != NULL)
            current = current->next;
        current->next = new_tower;
    }
    list->count++;
    return 0;
}

void draw_towers(sf_render_window_t *window, tower_list_t *list, int j)
{
    tower_t *current = list->head;

    while (current != NULL) {
        sfRenderWindow_drawCircleShape(window, current->circle, NULL);
        if (current->sprite && j == 1) {
            sfRenderWindow_drawSprite(window, current->sprite, NULL);
        }
        current = current->next;
    }
}

void destroy_tower_list(tower_list_t *list)
{
    tower_t *current;
    tower_t *next;
    const sfTexture *texture;

    if (!list)
        return;
    current = list->head;
    while (current != NULL) {
        next = current->next;
        if (current->circle)
            sfCircleShape_destroy(current->circle);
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
