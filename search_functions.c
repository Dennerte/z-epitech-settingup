/*
** EPITECH PROJECT, 2025
** search_functions.c
** File description:
** All functions to search for the biggest square
*/

#include "my_setting_up.h"

/*
** Resets the temp board struct.
** Returns nothing.
*/
static void reset_struct(temp_t *temp_board, brd_t *board)
{
    temp_board->board[board->rows] = NULL;
    temp_board->max_size = 0;
    temp_board->max_row = 0;
    temp_board->max_col = 0;
}

/*
** Calculates the dynamic programming table and updates
** the maximum square found.
** Returns nothing.
*/
static void calculate_dp_and_update_max(brd_t *board,
    temp_t *tmp,
    int i,
    int j)
{
    int min;

    if (board->board[i][j] == 'o') {
        tmp->dp[i][j] = 0;
    } else if (i == 0 || j == 0) {
        tmp->dp[i][j] = 1;
    } else {
        min = tmp->dp[i - 1][j] < tmp->dp[i][j - 1] ?
            tmp->dp[i - 1][j] : tmp->dp[i][j - 1];
        min = min < tmp->dp[i - 1][j - 1] ? min : tmp->dp[i - 1][j - 1];
        tmp->dp[i][j] = min + 1;
    }
    if (tmp->dp[i][j] > tmp->max_size) {
        tmp->max_size = tmp->dp[i][j];
        tmp->max_row = i;
        tmp->max_col = j;
    }
}

/*
** Changes the characters in the board to 'x' for the biggest square found.
** Returns nothing.
*/
static void change_char(brd_t *board, temp_t *t)
{
    for (int i = t->max_row - t->max_size + 1; i <= t->max_row; i++) {
        for (int j = t->max_col - t->max_size + 1; j <= t->max_col; j++) {
            board->board[i][j] = 'x';
        }
    }
}

/*
** Frees the allocated memory for the temporary board structure.
** Returns nothing.
*/
static void free_malloc(brd_t *board, temp_t *temp)
{
    for (int i = 0; i < board->rows; i++) {
        free(temp->board[i]);
        free(temp->dp[i]);
    }
    free(temp->board);
    free(temp->dp);
}

/*
** Searches for the biggest square in the board.
** Returns 0 on success, -1 on failure.
*/
int search_square(brd_t *board)
{
    temp_t temp_board;

    temp_board.buffer = board->buffer;
    temp_board.board = malloc(sizeof(char *) * (board->rows + 1));
    if (!temp_board.board)
        return -1;
    reset_struct(&temp_board, board);
    temp_board.dp = malloc(sizeof(int *) * board->rows);
    for (int i = 0; i < board->rows; i++) {
        temp_board.board[i] = malloc(sizeof(char) * (board->colums + 1));
        temp_board.dp[i] = malloc(sizeof(int) * board->colums);
        for (int j = 0; j < board->colums; j++) {
            temp_board.board[i][j] = board->board[i][j];
            calculate_dp_and_update_max(board, &temp_board, i, j);
        }
        temp_board.board[i][board->colums] = '\0';
    }
    change_char(board, &temp_board);
    free_malloc(board, &temp_board);
    return 0;
}
