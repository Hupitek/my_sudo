/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** my_sudo
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "return_macro.h"
#include "struct_my_sudo.h"
#include "func_my_sudo.h"
#include "struct_flag.h"

flag_t const tab[] = {
    {&no_flag, NO_FLAG},
    {&u_flag, U_FLAG},
    {&g_flag, G_FLAG}
};

int my_sudo_func(my_sudo_t *my_sudo, int ac, char **av)
{
    if (parcing_arg(ac, av, my_sudo) == ERROR_EXIT) {
        h_flag(1);
        return ERROR_EXIT;
    }
    if (my_sudo->flag == H_FLAG)
        return h_flag(0);
    if (my_sudo->flag == NO_FLAG || my_sudo->flag == G_FLAG) {
        get_user(my_sudo, getuid());
        if (my_sudo->user == NULL)
            return ERROR_EXIT;
    }
    if (tab[my_sudo->flag].func(ac, av, my_sudo) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}
