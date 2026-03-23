/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-bsrobotfactory-5
** File description:
** with-padding
*/

#include <stdio.h>

int main(void)
{
    FILE *file = fopen("one-structure.yolo", "w");
    struct {
        int number;
        char character;
        char phrase[40];
    } data = {192837, 'k', "Corewar is swag!!"};

    if (file == NULL)
        return 84;
    fwrite(&data, sizeof(data), 1, file);
    fclose(file);
    return 0;
}
