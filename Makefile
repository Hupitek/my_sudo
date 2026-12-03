##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## test Makefile
##

CC	= 	 clang

CFLAGS 	=	-Iinclude/

LDFLAGS  = 	-Llib/my

LDLIBS   = 	-lmy -lcrypt

SRC 	=	src/my_sudo.c	\
			src/data/get_shadow_data.c	\
			src/data/get_input_pwd.c	\
			src/data/get_sudoers_data.c	\
			src/data/get_group_data.c	\
			src/free/free_my_sudo.c	\
			src/action/compare_pwd.c	\
			src/action/incorrect_pwd.c	\
			src/action/hash_pwd.c	\
			src/action/exec_command.c	\
			src/action/exec_flag_command.c	\
			src/init/init_my_sudo.c	\
			src/flag/no_flag.c	\
			src/flag/h_flag.c	\
			src/flag/u_flag.c	\
			src/flag/g_flag.c	\
			src/parcing/parcing_arg.c	\
			src/main.c	\

TEST_SRC	=	src/my_sudo.c	\
				src/data/get_shadow_data.c	\
				src/data/get_input_pwd.c	\
				src/data/get_sudoers_data.c	\
				src/data/get_group_data.c	\
				src/free/free_my_sudo.c	\
				src/action/compare_pwd.c	\
				src/action/incorrect_pwd.c	\
				src/action/hash_pwd.c	\
				src/action/exec_command.c	\
				src/action/exec_user_command.c	\
				src/init/init_my_sudo.c	\
				src/flag/no_flag.c	\
				src/flag/h_flag.c	\
				src/flag/u_flag.c	\
				src/flag/g_flag.c	\
				src/parcing/parcing_arg.c	\

OBJ_DIR	=	obj

OBJ	 = 	$(SRC:src/%.c=$(OBJ_DIR)/%.o)

NAME	 = 	my_sudo

TEST_NAME	=	unit_tests

all: 	$(NAME)

$(NAME):	$(OBJ)
	make -C lib/my/
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS)

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

.NOTPARALLEL: debug
debug: CFLAGS += -g
debug: fclean $(OBJ)
	make -C lib/my/
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)
	chmod +s $(NAME)

.NOTPARALLEL: codingstyle
codingstyle: CC = epiclang
codingstyle: CFLAGS += -Wall -Wextra -Werror
codingstyle: fclean $(OBJ)
	make -C lib/my/
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

.NOTPARALLEL: fanalyzer
fanalyzer: CC = gcc -fanalyzer
fanalyzer: fclean $(OBJ)
	make -C lib/my/
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

.NOTPARALLEL: sudo
sudo:	$(NAME)
	sudo chown root my_sudo
	sudo chmod +s my_sudo

.NOTPARALLEL: unit_tests
unit_tests: CC = gcc
unit_tests: $(OBJ) $(NAME)
	$(CC) -o $(TEST_NAME) $(TEST_SRC) test/unit_test.c $(CFLAGS) $(LDFLAGS) $(LDLIBS) --coverage -lcriterion

.NOTPARALLEL: tests_run
tests_run: CC = gcc
tests_run: $(OBJ) $(NAME) unit_tests
	./$(TEST_NAME)

clean:
	rm -rf $(OBJ_DIR)
	make clean -C lib/my/

fclean: clean
	rm -rf $(NAME)
	rm -rf ./$(NAME)
	rm -f *.gcno
	rm -f *.gcda
	rm -f $(TEST_NAME)
	make fclean -C lib/my

.NOTPARALLEL: re
re: 	fclean all

.PHONY: all debug codingstyle clean fclean re sudo
