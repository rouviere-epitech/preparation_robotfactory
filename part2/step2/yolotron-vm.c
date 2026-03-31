/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-bsrobotfactory-5
** File description:
** yolotron-vm
*/

#include "utils.h"
#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

static int operate(uint8_t opcode, int operand1, int operand2)
{
    switch (opcode) {
        case 0x01:
            return operand1 + operand2;
        case 0x02:
            return operand1 - operand2;
        case 0x03:
            return operand1 * operand2;
        case 0x04:
            return operand1 / operand2;
        default:
            return 0;
    }
}

int open_file(const char *filename)
{
    int fd = -1;

    if (!filename)
        return ERROR;
    fd = open(filename, O_RDONLY);
    if (fd == -1)
        return ERROR;
    return fd;
}

int put_text(int fd)
{
    char *buffer = NULL;
    int length = 0;

    if (fd == -1)
        return ERROR;
    if (read(fd, &length, sizeof(int)) != sizeof(int))
        return ERROR;
    buffer = malloc(sizeof(char) * (length + 1));
    if (!buffer)
        return ERROR;
    if (read(fd, buffer, length) != length) {
        free(buffer);
        return ERROR;
    }
    buffer[length] = '\0';
    printf("%s\n", buffer);
    free(buffer);
    return SUCCESS;
}

int calculate(int fd, uint8_t opcode)
{
    int operand1 = 0;
    int operand2 = 0;
    int result = 0;

    if (opcode < 0x01 || opcode > 0x04 || fd == -1)
        return ERROR;
    if (read(fd, &operand1, sizeof(int)) != sizeof(int))
        return ERROR;
    if (read(fd, &operand2, sizeof(int)) != sizeof(int))
        return ERROR;
    result = operate(opcode, operand1, operand2);
    if (printf("%d\n", result) < 0)
        return ERROR;
    return SUCCESS;
}

int read_and_print(int fd, uint8_t opcode)
{
    while (read(fd, &opcode, 1) == 1) {
        if (opcode == 0x04)
            put_text(fd);
        else {
            calculate(fd, opcode);
        }
    }
    return SUCCESS;
}

int main(int argc, char **argv)
{
    int fd = -1;
    uint8_t opcode = 0;

    if (argc != 2)
        return ERROR;
    fd = open_file(argv[1]);
    if (fd == -1)
        return ERROR;
    if (read_and_print(fd, opcode) != SUCCESS) {
        close(fd);
        return ERROR;
    }
    close(fd);
    return 0;
}
