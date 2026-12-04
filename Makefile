##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## test Makefile
##

CC	= 	 gcc -g

CFLAGS 	=	-Iinclude/

LDFLAGS  = 	-Llib/my

LDLIBS   = 	-lmy -lcrypt

SRC 	=	src/my_sudo.c	\
			src/data/get_shadow_data.c	\
			src/data/get_input_pwd.c	\
			src/data/get_sudoers_data.c	\
			src/data/get_group_data.c	\
			src/data/get_user.c	\
			src/data/get_id_user.c	\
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
				src/data/get_user.c	\
				src/data/get_id_user.c	\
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

OBJ_DIR	=	obj

OBJ	 = 	$(SRC:src/%.c=$(OBJ_DIR)/%.o)

NAME	 = 	my_sudo

TEST_NAME	=	unit_tests

RED	=	\033[0;31m

GREEN =	\033[2;32m

CYAN	=	\033[1;36m

BLUE	=	\033[0;34m

WHITE	=	\033[0;37m

NC	=	\033[0m

all: 	$(NAME)

$(NAME):	$(OBJ)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}  Compilation complete   ${NC}"
	@echo "${BLUE}=========================${NC}"
	@make --no-print-directory -C lib/my/
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}      Lib complete       ${NC}"
	@echo "${BLUE}=========================${NC}"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS)

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@ && echo "${CYAN}[ OK ]${WHITE} $< ${NC}" || echo "${RED}[ KO ]${WHITE} $< ${NC}"

.NOTPARALLEL: debug
debug: CFLAGS += -g
debug: fclean $(OBJ)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}  Compilation complete   ${NC}"
	@echo "${BLUE}=========================${NC}"
	@make --no-print-directory -C lib/my/
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}      Lib complete       ${NC}"
	@echo "${BLUE}=========================${NC}"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

.NOTPARALLEL: codingstyle
codingstyle: CC = epiclang
codingstyle: CFLAGS += -Wall -Wextra -Werror
codingstyle: fclean $(OBJ)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}  Compilation complete   ${NC}"
	@echo "${BLUE}=========================${NC}"
	@make --no-print-directory -C lib/my/
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}      Lib complete       ${NC}"
	@echo "${BLUE}=========================${NC}"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

.NOTPARALLEL: fanalyzer
fanalyzer: CC = gcc -fanalyzer
fanalyzer: fclean $(OBJ)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}  Compilation complete   ${NC}"
	@echo "${BLUE}=========================${NC}"
	@make --no-print-directory -C lib/my/
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}      Lib complete       ${NC}"
	@echo "${BLUE}=========================${NC}"
	@$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS) $(GFLAGS)

.NOTPARALLEL: sudo
sudo:	$(NAME)
	@sudo chown root $(NAME)
	@sudo chmod +s $(NAME)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}      Perm complete      ${NC}"
	@echo "${BLUE}=========================${NC}"

.NOTPARALLEL: unit_tests
unit_tests: CC = gcc
unit_tests: $(OBJ) $(NAME)
	@$(CC) -o $(TEST_NAME) $(TEST_SRC) test/unit_test.c $(CFLAGS) $(LDFLAGS) $(LDLIBS) --coverage -lcriterion
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}   Unit test complete    ${NC}"
	@echo "${BLUE}=========================${NC}"

.NOTPARALLEL: tests_run
tests_run: CC = gcc
tests_run: $(OBJ) $(NAME) unit_tests
	@./$(TEST_NAME)
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}    Test run complete    ${NC}"
	@echo "${BLUE}=========================${NC}"

clean:
	@rm -rf $(OBJ_DIR)
	@make clean --no-print-directory -C lib/my/
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}     Clean complete      ${NC}"
	@echo "${BLUE}=========================${NC}"

fclean: clean
	@rm -rf $(NAME)
	@rm -rf ./$(NAME)
	@rm -f *.gcno
	@rm -f *.gcda
	@rm -f $(TEST_NAME)
	@make fclean --no-print-directory -C lib/my
	@echo "${BLUE}=========================${NC}"
	@echo "${CYAN}     Fclean complete     ${NC}"
	@echo "${BLUE}=========================${NC}"

.NOTPARALLEL: re
re: 	fclean all

.PHONY: all debug codingstyle clean fclean re sudo
