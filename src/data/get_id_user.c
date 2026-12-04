/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** get_id_user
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

static
int fill_user(my_sudo_t *my_sudo, char *line)
{
    int indice = 0;
    int size = 0;
    char *temp = NULL;

    for (; line[indice] != '\0' && line[indice] != ':'; indice++);
    indice++;
    for (; line[indice] != '\0' && line[indice] != ':'; indice++);
    indice++;
    for (int i = indice; line[i] != '\0' && line[i] != ':'; i++)
        size++;
    temp = malloc(sizeof(char) * (size + 1));
    if (temp == NULL)
        return SUCCESS_EXIT;
    for (int i = 0; line[i + indice] != '\0' && line[i + indice] != ':'; i++)
        temp[i] = line[i + indice];
    temp[size] = '\0';
    my_sudo->id_user = (uid_t)atoi(temp);
    free(temp);
    return SUCCESS_EXIT;
}

static
int fill_line(FILE *fp, my_sudo_t *my_sudo)
{
    struct stat sarg;
    char *line = NULL;
    size_t size;

    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    stat(ETC_PASSWD, &sarg);
    while (getline(&line, &size, fp) != -1) {
        if (my_strstr(line, my_sudo->user) != NULL) {
            fill_user(my_sudo, line);
            break;
        }
    }
    if (line == NULL)
        return ERROR_EXIT;
    free(line);
    return SUCCESS_EXIT;
}

int get_id_user(my_sudo_t *my_sudo)
{
    FILE *fp = fopen(ETC_PASSWD, "r");
    char *user_id = NULL;

    if (!fp)
        return ERROR_EXIT;
    if (fill_line(fp, my_sudo) == ERROR_EXIT)
        return ERROR_EXIT;
    fclose(fp);
    free(user_id);
    return SUCCESS_EXIT;
}
