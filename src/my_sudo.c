/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** my_sudo
*/

#include <stdio.h>
#include "return_macro.h"
#include "struct_my_sudo.h"
#include "func_my_sudo.h"
#include "struct_flag.h"

flag_t const tab[] = {
    {&no_flag, NO_FLAG},
    {&u_flag, U_FLAG}
};

int my_sudo_func(my_sudo_t *my_sudo, int ac, char **av, char **env)
{
    if (parcing_arg(ac, av, my_sudo) == ERROR_EXIT) {
        h_flag();
        return ERROR_EXIT;
    }
    if (my_sudo->flag == H_FLAG)
        return h_flag();
    if (my_sudo->flag == NO_FLAG) {
        if (get_user(env, my_sudo) == ERROR_EXIT)
            return ERROR_EXIT;
    }
    if (tab[my_sudo->flag].func(ac, av, my_sudo) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}
