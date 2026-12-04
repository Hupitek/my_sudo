#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "func_my_sudo.h"
#include "return_macro.h"
#include "struct_flag.h"
#include "struct_my_sudo.h"

int fill_user(my_sudo_t *my_sudo, char *buff);
int fill_user_id(char **user_id, int uid);
char *init_buff(char *buff, int *size);

static
void quiet(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

static
void quiet_no_tty(void)
{
    quiet();
    freopen("/dev/null", "r", stdin);
}

static
my_sudo_t make_data(const char *user)
{
    my_sudo_t data;

    init_my_sudo(&data);
    if (user != NULL)
        data.user = strdup(user);
    return data;
}

Test(init, fields_are_null)
{
    my_sudo_t data = make_data(NULL);

    cr_assert_null(data.user);
    cr_assert_null(data.pwd_user);
    cr_assert_null(data.salt);
    cr_assert_null(data.hash_algo);
    cr_assert_null(data.pwd_input);
    cr_assert_null(data.pwd_input_hash);
}

Test(init, perm_is_true)
{
    my_sudo_t data = make_data(NULL);

    cr_assert(data.perm);
}

Test(free, null_fields)
{
    my_sudo_t data = make_data(NULL);

    free_my_sudo(&data);
    cr_assert_null(data.user);
}

Test(free, filled_fields)
{
    my_sudo_t data = make_data("alice");

    data.pwd_user = strdup("hash");
    data.salt = strdup("$salt");
    data.hash_algo = strdup("$6");
    data.pwd_input = strdup("secret");
    free_my_sudo(&data);
    cr_assert_not_null(data.user);
}

Test(parcing, no_arguments, .init = quiet)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", NULL};

    cr_assert_eq(parcing_arg(1, av, &data), ERROR_EXIT);
}

Test(parcing, flag_h, .init = quiet)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-h", NULL};

    cr_assert_eq(parcing_arg(2, av, &data), SUCCESS_EXIT);
    cr_assert_eq(data.flag, H_FLAG);
}

Test(parcing, flag_u, .init = quiet)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-u", "root", "ls", NULL};

    cr_assert_eq(parcing_arg(4, av, &data), SUCCESS_EXIT);
    cr_assert_eq(data.flag, U_FLAG);
}

Test(parcing, flag_g, .init = quiet)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-g", "root", "ls", NULL};

    cr_assert_eq(parcing_arg(4, av, &data), SUCCESS_EXIT);
    cr_assert_eq(data.flag, G_FLAG);
}

Test(parcing, no_flag, .init = quiet)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "ls", NULL};

    cr_assert_eq(parcing_arg(2, av, &data), SUCCESS_EXIT);
    cr_assert_eq(data.flag, NO_FLAG);
}

Test(parcing, flag_after_command, .init = quiet)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "ls", "-h", NULL};

    cr_assert_eq(parcing_arg(3, av, &data), SUCCESS_EXIT);
    cr_assert_eq(data.flag, H_FLAG);
}

Test(parcing, invalid_flag, .init = quiet)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-z", "ls", NULL};

    cr_assert_eq(parcing_arg(3, av, &data), ERROR_EXIT);
}

Test(parcing, single_dash, .init = quiet)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-", NULL};

    cr_assert_eq(parcing_arg(2, av, &data), ERROR_EXIT);
}

Test(parcing, too_long_flag, .init = quiet)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-uu", NULL};

    cr_assert_eq(parcing_arg(2, av, &data), ERROR_EXIT);
}

Test(h_flag, to_stdout, .init = quiet)
{
    cr_assert_eq(h_flag(0), SUCCESS_EXIT);
}

Test(h_flag, to_stderr, .init = quiet)
{
    cr_assert_eq(h_flag(1), SUCCESS_EXIT);
}

Test(compare, same)
{
    cr_assert_eq(compare_pwd("$abc", "$abc"), SUCCESS_EXIT);
}

Test(compare, different)
{
    cr_assert_eq(compare_pwd("$abc", "$xyz"), ERROR_EXIT);
}

Test(compare, longer)
{
    cr_assert_eq(compare_pwd("$abc", "$abcd"), ERROR_EXIT);
}

Test(compare, empty)
{
    cr_assert_eq(compare_pwd("", ""), SUCCESS_EXIT);
}

Test(hash, sets_hash)
{
    my_sudo_t data = make_data(NULL);

    data.pwd_input = strdup("pw");
    data.hash_algo = strdup("$6");
    data.salt = strdup("$salt");
    cr_assert_eq(hash_pwd(&data), SUCCESS_EXIT);
    cr_assert_eq(data.pwd_input_hash[0], '$');
}

Test(hash, different_password)
{
    my_sudo_t data = make_data(NULL);
    char *first = NULL;

    data.hash_algo = strdup("$6");
    data.salt = strdup("$salt");
    data.pwd_input = strdup("one");
    hash_pwd(&data);
    first = strdup(data.pwd_input_hash);
    data.pwd_input = strdup("two");
    hash_pwd(&data);
    cr_assert_str_neq(data.pwd_input_hash, first);
}

Test(input, no_tty, .init = quiet_no_tty)
{
    my_sudo_t data = make_data(NULL);

    cr_assert_eq(get_pwd_input(&data), ERROR_EXIT);
}

Test(user, id_to_string)
{
    char *id = NULL;

    cr_assert_eq(fill_user_id(&id, 42), SUCCESS_EXIT);
    cr_assert_str_eq(id, "42");
}

Test(user, fill_name)
{
    my_sudo_t data = make_data(NULL);
    char line[] = "alice:x:1000:1000";

    cr_assert_eq(fill_user(&data, line), SUCCESS_EXIT);
    cr_assert_eq(strncmp(data.user, "alice", 5), 0);
}

Test(user, root_uid)
{
    my_sudo_t data = make_data(NULL);

    cr_assert_eq(get_user(&data, 0), SUCCESS_EXIT);
    cr_assert_eq(strncmp(data.user, "root", 4), 0);
}

Test(user, unknown_uid)
{
    my_sudo_t data = make_data(NULL);

    cr_assert_eq(get_user(&data, 987654321), SUCCESS_EXIT);
    cr_assert_null(data.user);
}

Test(user, group_buffer_size)
{
    int size = 0;
    char *buff = init_buff(NULL, &size);

    cr_assert_not_null(buff);
    cr_assert_gt(size, 0);
}

Test(shadow, unknown_user, .init = quiet)
{
    my_sudo_t data = make_data("zz_no_such_user_zz");

    cr_assert_eq(get_shadow_data(&data), ERROR_EXIT);
}

Test(sudoers, unknown_user_denied)
{
    my_sudo_t data = make_data("zz_no_such_user_zz");

    cr_assert_eq(get_sudoers_data(&data), SUCCESS_EXIT);
    cr_assert_not(data.perm);
}

Test(group, too_few_args, .init = quiet)
{
    char *av[] = {"./my_sudo", "-g", "root", NULL};

    cr_assert_eq(get_group_data(3, av), ERROR_EXIT);
}

Test(group, unknown_group, .init = quiet)
{
    char *av[] = {"./my_sudo", "-g", "zz_no_such_group_zz", "ls", NULL};

    cr_assert_eq(get_group_data(4, av), ERROR_EXIT);
}

Test(exec, command_not_found, .init = quiet)
{
    char *av[] = {"./my_sudo", "zz_no_such_cmd_zz", NULL};

    cr_assert_eq(exec_command(2, av), ERROR_EXIT);
}

Test(exec, flag_command_not_found, .init = quiet)
{
    char *av[] = {"./my_sudo", "-u", "root", "zz_no_such_cmd_zz", NULL};

    cr_assert_eq(exec_flag_command(4, av), ERROR_EXIT);
}

Test(u_flag, missing_command, .init = quiet_no_tty)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-u", "root", NULL};

    cr_assert_eq(u_flag(3, av, &data), ERROR_EXIT);
}

Test(u_flag, unknown_user, .init = quiet_no_tty)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-u", "zz_no_such_user_zz", "ls", NULL};

    cr_assert_eq(u_flag(4, av, &data), ERROR_EXIT);
}

Test(no_flag, unknown_user, .init = quiet_no_tty)
{
    my_sudo_t data = make_data("zz_no_such_user_zz");
    char *av[] = {"./my_sudo", "ls", NULL};

    cr_assert_eq(no_flag(2, av, &data), ERROR_EXIT);
}

Test(g_flag, missing_command, .init = quiet_no_tty)
{
    my_sudo_t data = make_data("root");
    char *av[] = {"./my_sudo", "-g", "root", NULL};

    cr_assert_eq(g_flag(3, av, &data), ERROR_EXIT);
}

Test(g_flag, unknown_group, .init = quiet_no_tty)
{
    my_sudo_t data = make_data("root");
    char *av[] = {"./my_sudo", "-g", "zz_no_such_group_zz", "ls", NULL};

    cr_assert_eq(g_flag(4, av, &data), ERROR_EXIT);
}

Test(my_sudo, no_args, .init = quiet_no_tty)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", NULL};

    cr_assert_eq(my_sudo_func(&data, 1, av), ERROR_EXIT);
}

Test(my_sudo, help, .init = quiet_no_tty)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-h", NULL};

    cr_assert_eq(my_sudo_func(&data, 2, av), SUCCESS_EXIT);
}

Test(my_sudo, invalid_flag, .init = quiet_no_tty)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-z", "ls", NULL};

    cr_assert_eq(my_sudo_func(&data, 3, av), ERROR_EXIT);
}

Test(my_sudo, user_flag_missing_args, .init = quiet_no_tty)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-u", NULL};

    cr_assert_eq(my_sudo_func(&data, 2, av), ERROR_EXIT);
}

Test(my_sudo, group_flag_missing_args, .init = quiet_no_tty)
{
    my_sudo_t data = make_data(NULL);
    char *av[] = {"./my_sudo", "-g", NULL};

    cr_assert_eq(my_sudo_func(&data, 2, av), ERROR_EXIT);
}

Test(group, root_group, .init = quiet)
{
    char *av[] = {"./my_sudo", "-g", "root", "ls", NULL};
    int expected = getuid() == 0 ? SUCCESS_EXIT : ERROR_EXIT;

    cr_assert_eq(get_group_data(4, av), expected);
}