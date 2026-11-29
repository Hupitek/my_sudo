/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** exec_user_command
*/

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include "return_macro.h"
#include "../../lib/my/include/my.h"

static
void display_command_error(char **arg)
{
    my_putstr_error("my_sudo: '");
    my_putstr_error(arg[0]);
    my_putstr_error("': command not found\n");
}

int exec_user_command(int ac, char **av)
{
    char **arg = NULL;
    int indice = 0;

    arg = malloc(sizeof(char*) * (ac - 2));
    if (arg == NULL)
        return ERROR_EXIT;
    for (int i = 3; av[i] != NULL; i++) {
        arg[indice] = av[i];
        indice++;
    }
    arg[indice] = NULL;
    if (execvp(arg[0], arg) != 0) {
        display_command_error(arg);
        return ERROR_EXIT;
    }
    return SUCCESS_EXIT;
}
