/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

int game_screen(char *filepath)
{
    sfVideoMode mode = {1920, 1080, 32};
    sf_render_window_t *window = sfRenderWindow_create(mode, "my_radar",
        sfResize | sfClose, NULL);
    sfImage *map = sfImage_createFromFile("src/map.png");
    sfTexture *texture = sfTexture_createFromImage(map, NULL);
    sfSprite *sprite = sfSprite_create();
    tower_list_t *towers = parse_towers_from_file(filepath);
    aircraft_list_t *aircrafts = parse_aircrafts_from_file(filepath);

    if (!towers || !aircrafts) {
        sfRenderWindow_destroy(window);
        return 84;
    }
    sfSprite_setTexture(sprite, texture, sfTrue);
    game(window, sprite, towers, aircrafts);
    destroy_tower_list(towers);
    destroy_aircraft_list(aircrafts);
    destroy_all(window, texture, sprite, map);
    return 0;
}

int main(int argc, char *argv[])
{
    char **array;

    if (argc != 2)
        return display_error();
    if (my_strcmp(argv[1], "-h") == 0)
        return display_usage();
    return game_screen(argv[1]);
}
