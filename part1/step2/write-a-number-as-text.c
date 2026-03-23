/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-bsrobotfactory-5
** File description:
** write-a-number-as-text
*/

#include <stdio.h>

int main(void)
{
    FILE *file = fopen("number-as-text.yolo", "w");

    if (file == NULL)
        return 84;
    fprintf(file, "12345678");
    fclose(file);
    return 0;
}
