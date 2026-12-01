/*
** EPITECH PROJECT, 2025
** print_result.c
** File description:
** Printfunctions for the program
*/

#include "my_setting_up.h"

/*
** Prints the board to the standard output.
** Returns nothing.
*/
void print_board(brd_t *board)
{
    for (int i = 0; i < board->rows; i++) {
        my_printf("%s\n", board->board[i]);
    }
}
