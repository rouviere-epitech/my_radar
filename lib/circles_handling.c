/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

int is_intersecting_circles(sfCircleShape *c1, sfCircleShape *c2)
{
    sfVector2f circle1 = sfCircleShape_getPosition(c1);
    int Cr = sfCircleShape_getRadius(c1);
    int Cx = circle1.x;
    int Cy = circle1.y;
    sfVector2f circle2 = sfCircleShape_getPosition(c2);
    int Dr = sfCircleShape_getRadius(c2);
    int Dx = circle2.x;
    int Dy = circle2.y;

    if ((Cx - Dx) * (Cx - Dx) + (Cy - Dy) * (Cy - Dy) <= (Cr + Dr) * (Cr + Dr)){
        sfCircleShape_setFillColor(c1, sfWhite);
        sfCircleShape_setFillColor(c2, sfWhite);
    }
    return 0;
}

sfCircleShape *create_circle(sfVector2f *position, float radius)
{
    sfCircleShape *circle = sfCircleShape_create();

    sfCircleShape_setOutlineColor(circle, sfWhite);
    sfCircleShape_setFillColor(circle, sfTransparent);
    sfCircleShape_setOutlineThickness(circle, 1);
    sfCircleShape_setPosition(circle, *position);
    sfCircleShape_setRadius(circle, radius);
    return circle;
}

static int horizontal_out(int pos)
{
    if (pos + 100 >= 800)
        pos -= 1;
    if (pos <= 0)
        pos += 1;
    return pos;
}

static int vertical_out(int pos)
{
    if (pos + 100 >= 600)
        pos -= 1;
    if (pos <= 0)
        pos += 1;
    return pos;
}

void move_circle(sfCircleShape *c1)
{
    sfVector2f circle1 = sfCircleShape_getPosition(c1);
    int Cx = circle1.x;
    int Cy = circle1.y;

    if (rand() % 2 == 1)
        Cx = circle1.x + rand() % 2;
    else
        Cx = circle1.x - rand() % 2;
    if (rand() % 2 == 1)
        Cy = circle1.y + rand() % 2;
    else
        Cy = circle1.y - rand() % 2;
    circle1.x = horizontal_out(Cx);
    circle1.y = vertical_out(Cy);
    sfCircleShape_setPosition(c1, circle1);
}

void color_circle(sfCircleShape *c1, sfCircleShape *c2)
{
    sfCircleShape_setFillColor(c1, sfTransparent);
    sfCircleShape_setFillColor(c2, sfTransparent);
}
