/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-bsrobotfactory-5
** File description:
** write-a-number-as-int
*/

#include <stdio.h>

int main(void)
{
    FILE *file = fopen("number-as-int.yolo", "w");
    int number = 12345678;

    if (file == NULL)
        return 84;
    fwrite(&number, sizeof(int), 1, file);
    fclose(file);
    return 0;
}
