/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

static int is_intersecting_circles(sfCircleShape *c1, sfCircleShape *c2)
{
    sfFloatRect mao = sfCircleShape_getGlobalBounds(c1);
    int Cx = mao.left;
    int Cy = mao.top;
    int Cr = mao.width;
    int Dx = mao.height;
    int Dy = 0;
    int Dr = 0;
    int a = (Cx - Dx) * (Cx - Dx);
    int b = (Cy - Dy) * (Cy - Dy);

    printf(" test %d\n", Cx);
    printf("%d\n", Cy);
    printf("%d\n", Cr);
    printf(" han %d\n", Dx);
    if (a + b <= (Cr + Dr) * (Cr + Dr))
        return 1;
    return 0;
}

static sfCircleShape *create_circle(sfVector2f *position, float radius)
{
    sfCircleShape *circle = sfCircleShape_create();

    sfCircleShape_setOutlineColor(circle, sfWhite);
    sfCircleShape_setFillColor(circle, sfTransparent);
    sfCircleShape_setOutlineThickness(circle, 1);
    sfCircleShape_setPosition(circle, *position);
    sfCircleShape_setRadius(circle, radius);
    return circle;
}

static void close_the_window(sfRenderWindow *window, sfEvent event)
{
    if (event.type == sfEvtClosed)
        sfRenderWindow_close(window);
    if (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape)
        sfRenderWindow_close(window);
}

static void game(sfRenderWindow *window)
{
    sfEvent event;
    sfVector2f position1 = {0, 1};
    sfVector2f position2 = {450, 250};
    sfCircleShape *first_circle = create_circle(&position1, 50);
    sfCircleShape *second_circle = create_circle(&position2, 50);

    while (sfRenderWindow_isOpen(window)) {
        while (sfRenderWindow_pollEvent(window, &event))
            close_the_window(window, event);
        sfRenderWindow_clear(window, sfBlack);
        if (is_intersecting_circles(first_circle, second_circle) == 1) {
            sfCircleShape_setFillColor(first_circle, sfTransparent);
            sfCircleShape_setFillColor(second_circle, sfTransparent);
        }
        sfRenderWindow_drawCircleShape(window, first_circle, NULL);
        sfRenderWindow_drawCircleShape(window, second_circle, NULL);
        sfRenderWindow_display(window);
    }
    sfCircleShape_destroy(first_circle);
}

int main(void)
{
    sfVideoMode mode = {800, 600, 32};
    sfRenderWindow *window = sfRenderWindow_create(mode, "my_radar",
        sfResize | sfClose, NULL);

    game(window);
    sfRenderWindow_destroy(window);
}
