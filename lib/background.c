/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

sfTexture *background_create(void)
{
    sfTexture *background= sfTexture_createFromFile("src/map.png", NULL);

    return background;
}
