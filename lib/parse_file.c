/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/

#include "my.h"

static char *get_file_data(char *str)
{
    struct stat sb;
    int fd = open(str, O_RDONLY);
    char *buffer;

    if (stat(str, &sb) == -1) {
        return NULL;
    }
    buffer = malloc(sizeof(char) * sb.st_size + 1);
    if (!buffer)
        return NULL;
    read(fd, buffer, sb.st_size + 1);
    buffer[sb.st_size] = '\0';
    close(fd);
    return buffer;
}

static int line_nbr(char *str)
{
    int i = 0;

    for (int a = 0; str[a] != '\0'; a++) {
        if (str[a] == '\n')
            i++;
    }
    return i;
}

static char **transfer(int size, char *buffer, char **array)
{
    int len = 0;
    int j = 0;

    for (int i = 0; i < size; i++) {
        len = 0;
        while (buffer[j + len] != '\n' && buffer[j + len] != '\0')
            len++;
        array[i] = malloc(sizeof(char *) * (len + 1));
        if (!array[i])
            return NULL;
        for (int a = 0; a < len; a++) {
            array[i][a] = buffer[j];
            j++;
        }
        array[i][len] = '\0';
        if (buffer[j] == '\n')
            j++;
    }
    return array;
}

static char **char_to_array(char *str)
{
    char *buffer = get_file_data(str);
    int size = line_nbr(buffer);
    char **array = malloc(sizeof(char *) * (size + 1));

    if (!array || !buffer)
        return NULL;
    array = transfer(size, buffer, array);
    array[size] = NULL;
    free(buffer);
    return array;
}

char **parse_file(char *str)
{
    char **array = char_to_array(str);

    if (!array)
        return NULL;
    for (int i = 0; array[i]; i++) {
        if (array[i][0] != 'A' && array[i][0] != 'T') {
            free_lines(array);
            return NULL;
        }
    }
    return array;
}
