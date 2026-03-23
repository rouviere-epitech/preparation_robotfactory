##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Create a makefile
##

NAME = test

CC	=	epiclang
CFLAGS = -W -Wall -Wextra -Werror -Iinclude

SRC = $(shell find -name '*.c')

OBJ = 	$(SRC:.c=.o)

all:	$(NAME)

$(NAME): $(OBJ)
	$(CC) -o $@ $(OBJ)

clean:
	$(RM) $(OBJ)

fclean:		clean
	$(RM) $(NAME)

re:		fclean all

%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@

.PHONY: all clean fclean re