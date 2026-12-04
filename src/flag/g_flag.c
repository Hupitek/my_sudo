/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** g_flag
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <grp.h>
#include "return_macro.h"
#include "struct_my_sudo.h"
#include "func_my_sudo.h"
#include "../../lib/my/include/my.h"

static
void display_perm_error(char **av)
{
    for (int i = 3; av[i] != NULL; i++) {
        my_putstr_error(av[i]);
        my_putstr_error(": ");
    }
    my_putstr_error("Permission denied\n");
}

static
int set_id(void)
{
    if (setgroups(0, NULL) < 0)
        return ERROR_EXIT;
    if (setuid(0) < 0)
        return ERROR_EXIT;
    if (seteuid(0) < 0)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}

static
int exec_action(int ac, char **av)
{
    if (set_id() == ERROR_EXIT)
        return ERROR_EXIT;
    if (exec_flag_command(ac, av) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}

int g_flag(int ac, char **av, my_sudo_t *my_sudo)
{
    if (get_group_data(ac, av) == ERROR_EXIT) {
        return ERROR_EXIT;
    }
    if (get_shadow_data(my_sudo) == ERROR_EXIT)
        return ERROR_EXIT;
    get_sudoers_data(my_sudo);
    if (my_sudo->perm == false) {
        display_perm_error(av);
        return ERROR_EXIT;
    }
    if (get_pwd_input(my_sudo))
        return ERROR_EXIT;
    hash_pwd(my_sudo);
    if (compare_pwd(my_sudo->pwd_user, my_sudo->pwd_input_hash) == ERROR_EXIT) {
        if (incorrect_pwd(my_sudo) == ERROR_EXIT)
            return ERROR_EXIT;
    }
    if (exec_action(ac, av) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}
