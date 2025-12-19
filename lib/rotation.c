/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

static float calculate_angle(float dx, float dy)
{
    float angle = atan2(dy, dx) * 180.0f / 3.14159265358979323846;

    return angle;
}

void rotate_aircraft_to_direction(aircraft_t *aircraft)
{
    float dx = aircraft->arrivee_x - aircraft->depart_x;
    float dy = aircraft->arrivee_y - aircraft->depart_y;

    if (dx == 0 && dy == 0) {
        aircraft->angle = 0;
    } else
        aircraft->angle = calculate_angle(dx, dy);
    if (aircraft->sprite)
        sfSprite_setRotation(aircraft->sprite, aircraft->angle);
}

void update_aircraft_rotation(aircraft_t *aircraft)
{
    if (!aircraft->sprite || aircraft->destroyed || aircraft->landed)
        return;
    sfSprite_setRotation(aircraft->sprite, aircraft->angle);
}
