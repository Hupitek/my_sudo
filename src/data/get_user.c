/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** get_user
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include "return_macro.h"
#include "struct_my_sudo.h"
#include "func_my_sudo.h"
#include "../../lib/my/include/my.h"
#include "macro.h"

int fill_user(my_sudo_t *my_sudo, char *buff)
{
    my_sudo->user = malloc(sizeof(char) * my_strcharlen(buff, ':') + 1);
    if (my_sudo->user == NULL)
        return ERROR_EXIT;
    my_strncpy(my_sudo->user, buff, my_strcharlen(buff, ':'));
    my_sudo->user[my_strcharlen(buff, ':')] = '\0';
    return SUCCESS_EXIT;
}

int fill_user_id(char **user_id, int uid)
{
    *user_id = malloc(sizeof(char) * my_count_nbr(uid) + 1);
    if (*user_id == NULL)
        return ERROR_EXIT;
    sprintf(*user_id, "%d", uid);
    return SUCCESS_EXIT;
}

int fill_buff(FILE *fp, char *user_id, my_sudo_t *my_sudo)
{
    struct stat sarg;
    char *buff = NULL;
    size_t size;

    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    stat(ETC_PASSWD, &sarg);
    while (getline(&buff, &size, fp) != -1) {
        if (my_strstr(buff, user_id) != NULL) {
            fill_user(my_sudo, buff);
            break;
        }
    }
    if (buff == NULL)
        return ERROR_EXIT;
    free(buff);
    return SUCCESS_EXIT;
}

int get_user(my_sudo_t *my_sudo, int uid)
{
    FILE *fp = fopen(ETC_PASSWD, "r");
    char *user_id = NULL;

    if (!fp)
        return ERROR_EXIT;
    if (fill_user_id(&user_id, uid) == ERROR_EXIT)
        return ERROR_EXIT;
    if (fill_buff(fp, user_id, my_sudo) == ERROR_EXIT)
        return ERROR_EXIT;
    fclose(fp);
    free(user_id);
    return SUCCESS_EXIT;
}
