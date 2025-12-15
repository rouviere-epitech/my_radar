/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

static void close_the_window(sfRenderWindow *window, sfEvent event)
{
    if (event.type == sfEvtClosed)
        sfRenderWindow_close(window);
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape)
        sfRenderWindow_close(window);
}

static void game(sfRenderWindow *window, sfSprite *sprite,
    tower_list_t *towers)
{
    sfEvent event;

    while (sfRenderWindow_isOpen(window)) {
        while (sfRenderWindow_pollEvent(window, &event))
            close_the_window(window, event);
        sfRenderWindow_clear(window, sfBlack);
        sfRenderWindow_drawSprite(window, sprite, NULL);
        draw_towers(window, towers);
        sfRenderWindow_display(window);
    }
}

int game_screen(char *filepath)
{
    sfVideoMode mode = {1920, 1080, 32};
    sf_render_window_t *window = sfRenderWindow_create(mode, "my_radar",
        sfResize | sfClose, NULL);
    sfImage *map = sfImage_createFromFile("src/map.png");
    sfTexture *texture = sfTexture_createFromImage(map, NULL);
    sfSprite *sprite = sfSprite_create();
    tower_list_t *towers = parse_towers_from_file(filepath);

    if (!towers) {
        sfRenderWindow_destroy(window);
        return 84;
    }
    sfSprite_setTexture(sprite, texture, sfTrue);
    game(window, sprite, towers);
    destroy_tower_list(towers);
    sfRenderWindow_destroy(window);
    sfTexture_destroy(texture);
    sfSprite_destroy(sprite);
    return 0;
}
