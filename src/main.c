/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** main
*/

#include "func_my_sudo.h"
#include "return_macro.h"

int main(int ac, char **av, char **env)
{
    my_sudo_t my_sudo = {0};

    init_my_sudo(&my_sudo);
    if (my_sudo_func(&my_sudo, ac, av, env) == ERROR_EXIT) {
        free_my_sudo(&my_sudo);
        return ERROR_EXIT;
    }
    return SUCCESS_EXIT;
}
