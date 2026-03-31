/*
** EPITECH PROJECT, 2026
** my_str_to_int
** File description:
** Converts a string to an integer
*/

int my_str_to_int(char *str)
{
    int res = 0;
    int sign = 1;
    int i = 0;

    if (str[0] == '-') {
        sign = -1;
        i = 1;
    }
    for (; str[i]; i++) {
        if (str[i] < '0' || str[i] > '9')
            return 0;
        res = res * 10 + (str[i] - '0');
    }
    return res * sign;
}
