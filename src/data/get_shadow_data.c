/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** get_shadow_data
*/

#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdio.h>
#include "macro.h"
#include "return_macro.h"
#include "struct_my_sudo.h"
#include "../../lib/my/include/my.h"

static
int get_pwd(char *line, my_sudo_t *my_sudo, int i_line)
{
    int size = 0;

    for (int i = i_line; line[i] != '\0' && line[i] != ':'; i++)
        size++;
    my_sudo->pwd_user = malloc(sizeof(char) * size + 2);
    if (my_sudo->pwd_user == NULL)
        return ERROR_EXIT;
    my_sudo->pwd_user[0] = '$';
    for (int i = 1; i <= size; i++) {
        my_sudo->pwd_user[i] = line[i - 1 + i_line];
    }
    my_sudo->pwd_user[size + 1] = '\0';
    return SUCCESS_EXIT;
}

static
int get_salt(char *line, my_sudo_t *my_sudo, int i_line)
{
    int size = 0;

    for (int i = i_line; line[i] != '\0' && line[i] != '$'; i++)
        size++;
    my_sudo->salt = malloc(sizeof(char) * size + 2);
    if (my_sudo->salt == NULL)
        return ERROR_EXIT;
    my_sudo->salt[0] = '$';
    for (int i = 1; i <= size; i++) {
        my_sudo->salt[i] = line[i - 1 + i_line];
    }
    my_sudo->salt[size + 1] = '\0';
    if (get_pwd(line, my_sudo, i_line + size + 1) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}

static
int get_hash_algo(char *line, my_sudo_t *my_sudo, int i_line)
{
    int size = 0;

    for (int i = i_line; line[i] != '\0' && line[i] != '$'; i++)
        size++;
    my_sudo->hash_algo = malloc(sizeof(char) * size + 2);
    if (my_sudo->hash_algo == NULL)
        return ERROR_EXIT;
    my_sudo->hash_algo[0] = '$';
    for (int i = 1; i <= size; i++) {
        my_sudo->hash_algo[i] = line[i - 1 + i_line];
    }
    my_sudo->hash_algo[size + 1] = '\0';
    if (get_salt(line, my_sudo, i_line + size + 1) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}

static
int get_user_info(my_sudo_t *my_sudo, char *line)
{
    int i = 0;

    for (; line[i] != '\0' && line[i] != ':'; i++);
    i += 2;
    if (get_hash_algo(line, my_sudo, i) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}

static
int fill_buff(my_sudo_t *my_sudo, FILE *fp)
{
    struct stat sarg;
    char *line = NULL;
    size_t size;

    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    stat(ETC_SHADOW_PATH, &sarg);
    while (getline(&line, &size, fp) != -1) {
        if (my_strstr(line, my_sudo->user) != NULL) {
            get_user_info(my_sudo, line);
            break;
        }
    }
    if (line == NULL)
        return ERROR_EXIT;
    free(line);
    return SUCCESS_EXIT;
}

int get_shadow_data(my_sudo_t *my_sudo)
{
    FILE *fp = fopen(ETC_SHADOW_PATH, "r");

    if (!fp)
        return ERROR_EXIT;
    if (fill_buff(my_sudo, fp) == ERROR_EXIT)
        return ERROR_EXIT;
    fclose(fp);
    return SUCCESS_EXIT;
}
