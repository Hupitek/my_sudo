#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "func_my_sudo.h"
#include "macro.h"
#include "return_macro.h"
#include "struct_flag.h"
#include "struct_my_sudo.h"

static void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(init_free, init_sets_defaults)
{
    my_sudo_t data;

    init_my_sudo(&data);
    cr_assert_null(data.user);
    cr_assert_null(data.pwd_user);
    cr_assert_null(data.salt);
    cr_assert_null(data.hash_algo);
    cr_assert_null(data.pwd_input);
    cr_assert_null(data.pwd_input_hash);
    cr_assert_eq(data.perm, false);
}

Test(init_free, free_allocated_fields)
{
    my_sudo_t data;

    init_my_sudo(&data);
    data.user = strdup("alice");
    data.pwd_user = strdup("hash");
    data.salt = strdup("salt");
    data.hash_algo = strdup("$6$");
    data.pwd_input = strdup("secret");
    data.pwd_input_hash = strdup("$6$salt$hash");
    free_my_sudo(&data);
    cr_assert(1);
}

Test(init_free, free_null_fields)
{
    my_sudo_t data;

    init_my_sudo(&data);
    free_my_sudo(&data);
    cr_assert(1);
}

Test(parcing, no_arguments, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", NULL};

    init_my_sudo(&data);
    cr_assert_eq(parcing_arg(1, av, &data), ERROR_EXIT);
}

Test(parcing, flag_h, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", "-h", NULL};

    init_my_sudo(&data);
    cr_assert_eq(parcing_arg(2, av, &data), SUCCESS_EXIT);
    cr_assert_eq(data.flag, H_FLAG);
}

Test(parcing, flag_u_valid, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", "-u", "root", "ls", NULL};

    init_my_sudo(&data);
    cr_assert_eq(parcing_arg(4, av, &data), SUCCESS_EXIT);
    cr_assert_eq(data.flag, U_FLAG);
}

Test(parcing, flag_u_missing_args, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", "-u", NULL};

    init_my_sudo(&data);
    cr_assert_eq(parcing_arg(2, av, &data), ERROR_EXIT);
}

Test(parcing, flag_u_missing_command, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", "-u", "root", NULL};

    init_my_sudo(&data);
    cr_assert_eq(parcing_arg(3, av, &data), ERROR_EXIT);
}

Test(parcing, flag_g_valid, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", "-g", "root", "ls", NULL};

    init_my_sudo(&data);
    cr_assert_eq(parcing_arg(4, av, &data), SUCCESS_EXIT);
    cr_assert_eq(data.flag, G_FLAG);
}

Test(parcing, flag_g_missing_args, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", "-g", NULL};

    init_my_sudo(&data);
    cr_assert_eq(parcing_arg(2, av, &data), ERROR_EXIT);
}

Test(parcing, no_flag_command, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", "ls", NULL};

    init_my_sudo(&data);
    cr_assert_eq(parcing_arg(2, av, &data), SUCCESS_EXIT);
    cr_assert_eq(data.flag, NO_FLAG);
}

Test(parcing, invalid_flag, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", "-z", "ls", NULL};

    init_my_sudo(&data);
    cr_assert_eq(parcing_arg(3, av, &data), ERROR_EXIT);
}

Test(h_flag, display_help, .init = redirect_all_std)
{
    int ret = h_flag();

    cr_assert_eq(ret, SUCCESS_EXIT);
    cr_assert_stdout_neq_str("");
}

Test(get_user, found_in_env)
{
    my_sudo_t data;
    char *env[] = {"PATH=/bin", "USER=alice", "HOME=/home/alice", NULL};

    init_my_sudo(&data);
    cr_assert_eq(get_user(env, &data), SUCCESS_EXIT);
    cr_assert_str_eq(data.user, "alice");
    free_my_sudo(&data);
}

Test(get_user, missing_in_env)
{
    my_sudo_t data;
    char *env[] = {"PATH=/bin", "HOME=/home/alice", NULL};

    init_my_sudo(&data);
    cr_assert_eq(get_user(env, &data), ERROR_EXIT);
    free_my_sudo(&data);
}

Test(get_user, empty_env)
{
    my_sudo_t data;
    char *env[] = {NULL};

    init_my_sudo(&data);
    cr_assert_eq(get_user(env, &data), ERROR_EXIT);
    free_my_sudo(&data);
}

Test(pwd, read_input_success, .init = redirect_all_std)
{
    FILE *f_stdin = cr_get_redirected_stdin();
    my_sudo_t data;

    init_my_sudo(&data);
    data.user = strdup("alice");
    fprintf(f_stdin, "mon_mot_de_passe\n");
    fclose(f_stdin);
    cr_assert_eq(get_pwd_input(&data), SUCCESS_EXIT);
    cr_assert_str_eq(data.pwd_input, "mon_mot_de_passe");
    free_my_sudo(&data);
}

Test(pwd, read_input_eof, .init = redirect_all_std)
{
    FILE *f_stdin = cr_get_redirected_stdin();
    my_sudo_t data;

    init_my_sudo(&data);
    data.user = strdup("alice");
    fclose(f_stdin);
    cr_assert_eq(get_pwd_input(&data), ERROR_EXIT);
    free_my_sudo(&data);
}

Test(pwd, hash_sha512_success)
{
    my_sudo_t data;

    init_my_sudo(&data);
    data.pwd_input = strdup("password");
    data.hash_algo = strdup("$6$");
    data.salt = strdup("salt");
    cr_assert_eq(hash_pwd(&data), SUCCESS_EXIT);
    cr_assert_not_null(data.pwd_input_hash);
    free_my_sudo(&data);
}

Test(pwd, hash_missing_fields)
{
    my_sudo_t data;

    init_my_sudo(&data);
    cr_assert_eq(hash_pwd(&data), ERROR_EXIT);
    free_my_sudo(&data);
}

Test(pwd, compare_matching_hashes)
{
    cr_assert_eq(compare_pwd("$6$salt$abc", "$6$salt$abc"), SUCCESS_EXIT);
}

Test(pwd, compare_different_hashes)
{
    cr_assert_eq(compare_pwd("$6$salt$abc", "$6$salt$xyz"), ERROR_EXIT);
}

Test(pwd, compare_null_hashes)
{
    cr_assert_eq(compare_pwd(NULL, "$6$salt$abc"), ERROR_EXIT);
    cr_assert_eq(compare_pwd("$6$salt$abc", NULL), ERROR_EXIT);
}

Test(pwd, incorrect_pwd_three_failures, .init = redirect_all_std)
{
    FILE *f_stdin = cr_get_redirected_stdin();
    my_sudo_t data;

    init_my_sudo(&data);
    data.user = strdup("alice");
    data.hash_algo = strdup("$6$");
    data.salt = strdup("salt");
    data.pwd_user = strdup("$6$salt$wrong_expected_hash");
    fprintf(f_stdin, "try1\ntry2\ntry3\n");
    fclose(f_stdin);
    cr_assert_eq(incorrect_pwd(&data), ERROR_EXIT);
    free_my_sudo(&data);
}

Test(my_sudo_func, run_help_flag, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", "-h", NULL};
    char *env[] = {"USER=alice", NULL};

    init_my_sudo(&data);
    cr_assert_eq(my_sudo_func(&data, 2, av, env), SUCCESS_EXIT);
    free_my_sudo(&data);
}

Test(my_sudo_func, run_no_args, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", NULL};
    char *env[] = {"USER=alice", NULL};

    init_my_sudo(&data);
    cr_assert_eq(my_sudo_func(&data, 1, av, env), ERROR_EXIT);
    free_my_sudo(&data);
}

Test(my_sudo_func, run_without_user_env, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", "ls", NULL};
    char *env[] = {NULL};

    init_my_sudo(&data);
    cr_assert_eq(my_sudo_func(&data, 2, av, env), ERROR_EXIT);
    free_my_sudo(&data);
}

Test(flags, u_flag_unknown_user, .init = redirect_all_std)
{
    my_sudo_t data;
    char *av[] = {"./my_sudo", "-u", "user_inexistant_99999", "ls", NULL};

    init_my_sudo(&data);
    cr_assert_eq(u_flag(4, av, &data), ERROR_EXIT);
    free_my_sudo(&data);
}