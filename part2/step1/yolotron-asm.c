/*
** EPITECH PROJECT, 2026
** G-CPE-200-MPL-2-1-bsrobotfactory-5
** File description:
** yolotron-asm
*/

#include "utils.h"
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <stdint.h>

static void free_array(char **array)
{
    if (!array)
        return;
    for (size_t i = 0; array[i] != NULL; i++) {
        if (array[i])
            free(array[i]);
    }
    free(array);
}

static char **parse_file(const char *filename)
{
    int fd = open(filename, O_RDONLY);
    struct stat st;
    char *buffer = NULL;
    char **lines = NULL;

    if (fd == -1)
        return NULL;
    if (fstat(fd, &st) == -1) {
        close(fd);
        return NULL;
    }
    buffer = malloc(st.st_size + 1);
    if (!buffer) {
        close(fd);
        return NULL;
    }
    if (read(fd, buffer, st.st_size) == -1) {
        free(buffer);
        close(fd);
        return NULL;
    }
    buffer[st.st_size] = '\0';
    close(fd);
    lines = str_to_word_array(buffer, '\n');
    free(buffer);
    if (!lines)
        return NULL;
    return lines;
}

static int get_operator_code(const char *operator)
{
    if (!operator)
        return -1;
    if (strcmp(operator, "add") == 0)
        return 1;
    if (strcmp(operator, "sub") == 0)
        return 2;
    if (strcmp(operator, "mul") == 0)
        return 3;
    if (strcmp(operator, "put") == 0)
        return 4;
    return -1;
}

static int write_text(char *text, FILE *file)
{
    int32_t len = 0;

    if (!text || !file)
        return ERROR;
    len = (int32_t)my_strlen(text);
    fwrite(text, sizeof(char), len, file);
    return SUCCESS;
}

static int write_number(int number, FILE *file)
{
    int32_t n = (int32_t)number;
    if (!file)
        return ERROR;
    fwrite(&n, sizeof(int32_t), 1, file);
    return SUCCESS;
}

static int write_opcode(int operator_code, FILE *file)
{
    uint8_t opcode = 0;

    if (!file || operator_code < 1 || operator_code > 4)
        return ERROR;
    if (operator_code == 1)
        opcode = 0x01;
    if (operator_code == 2)
        opcode = 0x02;
    if (operator_code == 3)
        opcode = 0x03;
    if (operator_code == 4)
        opcode = 0x04;
    fwrite(&opcode, sizeof(uint8_t), 1, file);
    return SUCCESS;
}

static int process(int operator_code, char **words, FILE *file)
{
    int operand1 = 0;
    int operand2 = 0;
    int32_t len = 0;

    write_opcode(operator_code, file);
    if (operator_code != 4) {
        operand1 = my_str_to_int(words[1]);
        operand2 = my_str_to_int(words[2]);
        write_number(operand1, file);
        write_number(operand2, file);
        return SUCCESS;
    } else {
        len = (int32_t)my_strlen(words[1]);
        fwrite(&len, sizeof(int32_t), 1, file);
        write_text(words[1], file);
        return SUCCESS;
    }
    return ERROR;
}

static int cut_line(const char *line, FILE *file)
{
    char **words = NULL;
    int operator_code = 0;

    if (line == NULL || file == NULL)
        return ERROR;
    words = str_to_word_array((char *)line, ' ');
    if (words == NULL)
        return ERROR;
    operator_code = get_operator_code(words[0]);
    if (operator_code == -1)
        return ERROR;
    if (process(operator_code, words, file) != SUCCESS) {
        free_array(words);
        return ERROR;
    }
    free_array(words);
    return SUCCESS;
}

static int transform(char *source, const char *dest)
{
    char **lines = parse_file(source);
    FILE *file = NULL;

    if (lines == NULL)
        return ERROR;
    file = fopen(dest, "wb");
    if (!file) {
        free_array(lines);
        return ERROR;
    }
    for (size_t i = 0; lines[i] != NULL; i++) {
        if (cut_line(lines[i], file) != SUCCESS) {
            free_array(lines);
            fclose(file);
            return ERROR;
        }
    }
    free_array(lines);
    fclose(file);
    return SUCCESS;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "-h") == 0) {
        if (write(1, "Usage: ./yolotron-asm [source file] [output file]\n", 51)
            == -1)
            return ERROR;
        return SUCCESS;
    }
    if (argc != 3)
        return ERROR;
    if (transform(argv[1], argv[2]) != SUCCESS)
        return ERROR;
    return SUCCESS;
}
