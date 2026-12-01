/*
** EPITECH PROJECT, 2025
** mylist
** File description:
** Linked list file and includes
*/

#ifndef MYLIST_H
    #define MYLIST_H

typedef struct linked_list {
    void *data;
    struct linked_list *next;
} linked_list_t;

linked_list_t *my_params_to_list(int ac, char *const *av);

#endif
