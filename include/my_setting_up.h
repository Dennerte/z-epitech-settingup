/*
** EPITECH PROJECT, 2025
** my_setting_up.h
** File description:
** .
*/

#ifndef MY_SETTING_UP_H
    #define MY_SETTING_UP_H

    #include "my.h"

typedef struct {
    char **board;
    char *buffer;
    int max_size;
    int max_row;
    int max_col;
    int **dp;
} temp_t;

typedef struct {
    char **board;
    int rows;
    int colums;
    char *buffer;
} brd_t;

int read_board_from_file(const char *path, brd_t *board);
void print_board(brd_t *board);
int search_square(brd_t *board);

#endif
