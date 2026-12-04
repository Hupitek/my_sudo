/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** get_input_pwd
*/

#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <stdio.h>
#include <string.h>
#include "return_macro.h"
#include "struct_my_sudo.h"
#include "../../lib/my/include/my.h"

#include <errno.h>

static
int get_pass(my_sudo_t *my_sudo)
{
    size_t size = 0;

    if (getline(&my_sudo->pwd_input, &size, stdin) != -1)
        my_sudo->pwd_input[strcspn(my_sudo->pwd_input, "\n")] = '\0';
    else {
        my_putchar('\n');
        return ERROR_EXIT;
    }
    my_putchar('\n');
    return SUCCESS_EXIT;
}

int disable_echo(struct  termios *new, struct  termios *old)
{
    if (tcgetattr(STDIN_FILENO, old) != 0)
        return ERROR_EXIT;
    *new = *old;
    new->c_lflag &= ~ECHO;
    return SUCCESS_EXIT;
}

int get_pwd_input(my_sudo_t *my_sudo)
{
    struct termios new;
    struct termios old;
    int disable = 0;

    my_putstr("[my_sudo: authenticate] Password: ");
    disable = disable_echo(&new, &old);
    if (disable != ERROR_EXIT)
        if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &new) != 0)
            return ERROR_EXIT;
    if (get_pass(my_sudo) == ERROR_EXIT) {
        if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &old) != 0)
            return ERROR_EXIT;
        return ERROR_EXIT;
    }
    if (disable != ERROR_EXIT)
        if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &old) != 0)
            return ERROR_EXIT;
    return SUCCESS_EXIT;
}
