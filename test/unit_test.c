/*
** EPITECH PROJECT, 2026
** my_sudo
** File description:
** Unit tests with Criterion for my_sudo
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include <crypt.h>
#include "return_macro.h"
#include "struct_my_sudo.h"
#include "struct_flag.h"
#include "func_my_sudo.h"

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(init_my_sudo, default_values)
{
    my_sudo_t my_sudo;

    init_my_sudo(&my_sudo);
    cr_assert_null(my_sudo.hash_algo);
    cr_assert_eq(my_sudo.perm, true);
    cr_assert_null(my_sudo.pwd_input);
    cr_assert_null(my_sudo.pwd_input_hash);
    cr_assert_null(my_sudo.pwd_user);
    cr_assert_null(my_sudo.salt);
    cr_assert_null(my_sudo.user);
}

Test(free_my_sudo, allocated_fields)
{
    my_sudo_t my_sudo;

    init_my_sudo(&my_sudo);
    my_sudo.hash_algo = strdup("$6$");
    my_sudo.pwd_input = strdup("secret");
    my_sudo.pwd_user = strdup("hashed_pwd");
    my_sudo.salt = strdup("$saltsalt");
    my_sudo.user = strdup("student");

    free_my_sudo(&my_sudo);
    cr_assert(1);
}

Test(parcing_arg, no_arguments)
{
    my_sudo_t my_sudo;
    char *av[] = {"./my_sudo", NULL};

    init_my_sudo(&my_sudo);
    cr_assert_eq(parcing_arg(1, av, &my_sudo), ERROR_EXIT);
}

Test(parcing_arg, no_flag_command)
{
    my_sudo_t my_sudo;
    char *av[] = {"./my_sudo", "ls", "-la", NULL};

    init_my_sudo(&my_sudo);
    cr_assert_eq(parcing_arg(3, av, &my_sudo), SUCCESS_EXIT);
    cr_assert_eq(my_sudo.flag, NO_FLAG);
}

Test(parcing_arg, h_flag)
{
    my_sudo_t my_sudo;
    char *av[] = {"./my_sudo", "-h", NULL};

    init_my_sudo(&my_sudo);
    cr_assert_eq(parcing_arg(2, av, &my_sudo), SUCCESS_EXIT);
    cr_assert_eq(my_sudo.flag, H_FLAG);
}

Test(parcing_arg, u_flag)
{
    my_sudo_t my_sudo;
    char *av[] = {"./my_sudo", "-u", "root", "ls", NULL};

    init_my_sudo(&my_sudo);
    cr_assert_eq(parcing_arg(4, av, &my_sudo), SUCCESS_EXIT);
    cr_assert_eq(my_sudo.flag, U_FLAG);
}

Test(parcing_arg, g_flag)
{
    my_sudo_t my_sudo;
    char *av[] = {"./my_sudo", "-g", "wheel", "ls", NULL};

    init_my_sudo(&my_sudo);
    cr_assert_eq(parcing_arg(4, av, &my_sudo), SUCCESS_EXIT);
    cr_assert_eq(my_sudo.flag, G_FLAG);
}

Test(parcing_arg, invalid_single_dash)
{
    my_sudo_t my_sudo;
    char *av[] = {"./my_sudo", "-", "ls", NULL};

    init_my_sudo(&my_sudo);
    cr_assert_eq(parcing_arg(3, av, &my_sudo), ERROR_EXIT);
}

Test(parcing_arg, invalid_long_flag)
{
    my_sudo_t my_sudo;
    char *av[] = {"./my_sudo", "-hu", "ls", NULL};

    init_my_sudo(&my_sudo);
    cr_assert_eq(parcing_arg(3, av, &my_sudo), ERROR_EXIT);
}

Test(get_user, valid_sudo_user_in_env)
{
    my_sudo_t my_sudo;
    char *env[] = {
        "PATH=/usr/bin:/bin",
        "USER=root",
        "SUDO_USER=epitech_student",
        NULL
    };

    init_my_sudo(&my_sudo);
    cr_assert_eq(get_user(env, &my_sudo), SUCCESS_EXIT);
    cr_assert_str_eq(my_sudo.user, "epitech_student");
    free_my_sudo(&my_sudo);
}

Test(get_user, missing_sudo_user_in_env)
{
    my_sudo_t my_sudo;
    char *env[] = {
        "PATH=/usr/bin:/bin",
        "USER=root",
        NULL
    };

    init_my_sudo(&my_sudo);
    cr_assert_eq(get_user(env, &my_sudo), ERROR_EXIT);
    cr_assert_null(my_sudo.user);
}

Test(hash_pwd, sha512_hash_verification)
{
    my_sudo_t my_sudo;
    char *expected_full = crypt("password123", "$6$saltsalt");
    char *expected_hash = expected_full + strlen("$6$saltsalt");

    init_my_sudo(&my_sudo);
    my_sudo.hash_algo = strdup("$6");
    my_sudo.salt = strdup("$saltsalt");
    my_sudo.pwd_input = strdup("password123");

    cr_assert_eq(hash_pwd(&my_sudo), SUCCESS_EXIT);
    cr_assert_not_null(my_sudo.pwd_input_hash);
    cr_assert_str_eq(my_sudo.pwd_input_hash, expected_hash);
    cr_assert_eq(compare_pwd(expected_hash, my_sudo.pwd_input_hash), SUCCESS_EXIT);
    free_my_sudo(&my_sudo);
}

Test(compare_pwd, matching_passwords)
{
    cr_assert_eq(compare_pwd("abc123hash", "abc123hash"), SUCCESS_EXIT);
}

Test(compare_pwd, different_passwords)
{
    cr_assert_eq(compare_pwd("abc123hash", "wronghash"), ERROR_EXIT);
}

Test(h_flag, valid_help_display, .init = redirect_all_std)
{
    char *av[] = {"./my_sudo", "-h", NULL};

    cr_assert_eq(h_flag(2, av), SUCCESS_EXIT);
    cr_assert_stdout_neq_str("");
}

Test(h_flag, too_many_arguments, .init = redirect_all_std)
{
    char *av[] = {"./my_sudo", "-h", "extra", NULL};

    cr_assert_eq(h_flag(3, av), ERROR_EXIT);
}

Test(exec_command, invalid_command, .init = redirect_all_std)
{
    char *av[] = {"./my_sudo", "non_existent_command_xyz", NULL};

    cr_assert_eq(exec_command(2, av), ERROR_EXIT);
    cr_assert_stderr_eq_str("my_sudo: 'non_existent_command_xyz': command not found\n");
}

Test(exec_user_command, invalid_command, .init = redirect_all_std)
{
    char *av[] = {"./my_sudo", "-u", "root", "non_existent_command_xyz", NULL};

    cr_assert_eq(exec_user_command(4, av), ERROR_EXIT);
    cr_assert_stderr_eq_str("my_sudo: 'non_existent_command_xyz': command not found\n");
}