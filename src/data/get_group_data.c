/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** get_group_data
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
int set_group(char **av, char *buff)
{
    char *line = my_strstr(buff, av[2]);
    gid_t gid = 0;

    if (line == NULL)
        return ERROR_EXIT;
    line += my_strcharlen(line, ':') + 1;
    line += my_strcharlen(line, ':') + 1;
    gid = (gid_t)my_getnbr(line);
    if (setgid(gid) != 0) {
        h_flag(1);
        return ERROR_EXIT;
    }
    return SUCCESS_EXIT;
}

char *init_buff(char *buff, int *size)
{
    struct stat sarg;

    stat(ETC_GROUP_PATH, &sarg);
    buff = malloc(sizeof(char) * sarg.st_size);
    *size = sarg.st_size;
    return buff;
}

int get_group_data(int ac, char **av)
{
    int fd = 0;
    char *buff = NULL;
    int size = 0;

    if (ac < 4) {
        h_flag(1);
        return ERROR_EXIT;
    }
    buff = init_buff(buff, &size);
    if (buff == NULL)
        return ERROR_EXIT;
    fd = open(ETC_GROUP_PATH, O_RDONLY);
    if (fd < 0)
        return ERROR_EXIT;
    read(fd, buff, size);
    close(fd);
    if (set_group(av, buff) == ERROR_EXIT)
        return ERROR_EXIT;
    free(buff);
    return SUCCESS_EXIT;
}
