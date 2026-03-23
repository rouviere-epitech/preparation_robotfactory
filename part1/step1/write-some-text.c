/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-bsrobotfactory-5
** File description:
** write-some-text
*/

#include <stdio.h>

int main(void)
{
    FILE *file = fopen("some-text.yolo", "w");

    if (file == NULL)
        return 84;
    fprintf(file, "Hello bambino\n");
    fclose(file);
    return 0;
}
