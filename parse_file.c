/*
** EPITECH PROJECT, 2025
** Parse_file.c
** File description:
** Code for reading the file, deciding the length
** and storing it in a struct.
*/

#include "my_setting_up.h"

/*
** Reads the entire content of a file specified by 'path'.
** Returns the buffer containing the file content on success, NULL on failure.
*/
static char *read_file(const char *path)
{
    struct stat st;
    int fd = open(path, O_RDONLY);
    char *buffer;

    if (fd == -1 || stat(path, &st) == -1)
        return NULL;
    buffer = malloc(st.st_size + 1);
    if (!buffer || (read(fd, buffer, st.st_size) != st.st_size)) {
        free(buffer);
        close(fd);
        return NULL;
    }
    buffer[st.st_size] = '\0';
    close(fd);
    return buffer;
}

/*
** Skips the first line of the board buffer.
** Returns the number of characters skipped.
*/
static int skip_first_line(brd_t *board)
{
    int i = 0;
    int start;

    while (board->buffer[i] && board->buffer[i] != '\n')
        i++;
    start = (board->buffer[i] == '\n') ? i + 1 : i;
    return start;
}

/*
** Resets the row to 0 and counts the number of rows in the board
** based on the number given in the file.
** Returns nothing.
*/
static void count_rows(brd_t *board)
{
    board->rows = 0;
    for (int i = 0; board->buffer[i] != '\n'; i++) {
        if (board->buffer[i] >= '0' && board->buffer[i] <= '9') {
            board->rows = board->rows * 10 + (board->buffer[i] - '0');
        }
    }
}

/*
** Resets the colums to 0 and counts the number of colums in the board
** based on the number given in the file.
** Returns nothing.
*/
static void count_colums(brd_t *board, int start)
{
    board->colums = 0;
    while (board->buffer[start + board->colums] &&
        board->buffer[start + board->colums] != '\n')
        board->colums++;
}

/*
** Allocates memory for the board's rows.
** Returns 0 on success, -1 on failure.
*/
static int allocate_board(brd_t *board)
{
    board->board = malloc(sizeof(char *) * board->rows);
    if (!board->board)
        return -1;
    return 0;
}

/*
** Fills a specific row of the board with data from the buffer.
** Returns 0 on success, -1 on failure.
*/
static int fill_row(brd_t *board, int row, int start)
{
    int j;

    board->board[row] = malloc(board->colums + 1);
    if (!board->board[row])
        return -1;
    for (j = 0; j < board->colums; j++)
        board->board[row][j] = board->buffer[start + j];
    board->board[row][j] = '\0';
    return 0;
}

/*
** Starts the process of reading the board from a file.
** Fills the brd_t (board) struct with the board data.
** Returns 0 on success, -1 on failure.
*/
int read_board_from_file(const char *path, brd_t *board)
{
    int start;

    board->buffer = read_file(path);
    if (!board->buffer)
        return -1;
    start = skip_first_line(board);
    count_rows(board);
    count_colums(board, start);
    if (board->rows <= 0 || board->colums <= 0 || allocate_board(board) == -1)
        return -1;
    for (int i = 0; i < board->rows; i++) {
        if (fill_row(board, i, start) == -1)
            return -1;
        start += board->colums + 1;
    }
    return 0;
}
