##
## EPITECH PROJECT, 2025
## Core Makefile
## File description:
## Makefile at the repository of the project
##

SRC = $(wildcard *.c)

OBJ = $(SRC:.c=.o)

NAME = setting_up

all:
	cd lib/my/ && make $@
	clang -o $(NAME) $(SRC) -I./include/ -I./lib/my -L./lib/my -lmy

debug:
	epiclang -o $(NAME) $(SRC) -I./include/ -I./lib/my -L./lib/my -lmy -g3

fclean:
	cd lib/my/ && make fclean
	find -name '*~' -delete -o -name '#*#' -delete
	rm -f $(NAME)

clean:
	cd lib/my/ && make clean
	find -name '*~' -delete -o -name '#*#' -delete

re: fclean all

git:
	git add .
	git commit -m "$m"
	git push
	git status
