/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** u_flag
*/

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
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
int set_user(int ac, char **av, my_sudo_t *my_sudo)
{
    if (ac <= 3) {
        h_flag(1);
        return ERROR_EXIT;
    }
    my_sudo->user = malloc(sizeof(char) * (strlen(av[2]) + 1));
    for (int i = 0; av[2][i] != '\0'; i++)
        my_sudo->user[i] = av[2][i];
    my_sudo->user[strlen(av[2])] = '\0';
    return SUCCESS_EXIT;
}

static
int set_id(my_sudo_t *my_sudo)
{
    if (setgroups(0, NULL) < 0)
        return ERROR_EXIT;
    if (setregid(0, 0) < 0)
        return ERROR_EXIT;
    if (setuid(my_sudo->id_user) < 0)
        return ERROR_EXIT;
    if (setreuid(0, 0) < 0)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}

static
int exec_action(int ac, char **av, my_sudo_t *my_sudo)
{
    if (set_id(my_sudo) == ERROR_EXIT)
        return ERROR_EXIT;
    if (exec_flag_command(ac, av) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}

int u_flag(int ac, char **av, my_sudo_t *my_sudo)
{
    if (set_user(ac, av, my_sudo) == ERROR_EXIT)
        return ERROR_EXIT;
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
    if (exec_action(ac, av, my_sudo) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}
