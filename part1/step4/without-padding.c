/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-bsrobotfactory-5
** File description:
** without-padding
*/

#include <stdio.h>

int main(void)
{
    FILE *file = fopen("several-variables.yolo", "w");
    int number = 192837;
    char character = 'k';
    char phrase[40] = "Corewar is swag!!";

    if (file == NULL)
        return 84;
    fwrite(&number, sizeof(int), 1, file);
    fwrite(&character, sizeof(char), 1, file);
    fwrite(phrase, sizeof(char), 40, file);
    fclose(file);
    return 0;
}
