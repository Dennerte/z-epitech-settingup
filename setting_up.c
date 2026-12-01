/*
** EPITECH PROJECT, 2025
** setting_up.c
** File description:
** Main function of the setting_up project
*/

#include "my_setting_up.h"

/*
** Main function that starts the program.
** Does basic error handling and calls other functions.
** Returns 0 on success, 84 on failure.
*/
int main(int argc, char **argv)
{
    brd_t board;

    if (argc != 2) {
        write(2, "Error: Too little arguments given.\n", 35);
        return 84;
    }
    if (read_board_from_file(argv[1], &board) == -1) {
        write(2, "Error: Could not read file.\n", 28);
        return 84;
    }
    search_square(&board);
    print_board(&board);
    free(board.buffer);
    return 0;
}
