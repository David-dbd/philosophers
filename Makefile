# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: davdiaz- <davdiaz-@student.42barcelona.    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/12/08 15:10:43 by davdiaz-          #+#    #+#              #
#    Updated: 2026/01/21 23:56:11 by davdiaz-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# -=-=-=-=-    NAME -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= #

NAME = philo

# -=-=-=-=-    FLAG -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-= #

CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iincludes
DEPFLAGS = -MMD -MP
#SANITIZE = -fsanitize=address

# -=-=-=-=-    COLOURS -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=- #

BOLD = \033[1m
GREEN      		= \033[1;92m
RED 			= \033[1;31m
BLUE 			= \033[1;34m
RESET           = \033[0m

# -=-=-=-=-    FILES -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=- #

SRCS = \
src/main.c \
src/data/init/init_general_data.c \
src/data/init/init_meals.c \
src/data/clean_program.c \
src/utils/libft.c \
src/engine_loop/choose_routine_type.c \
src/engine_loop/routines.c \
src/engine_loop/activities.c \
src/engine_loop/print_activity.c \
src/engine_loop/check_philos.c \
src/engine_loop/philo_time.c \
src/engine_loop/philo_dead.c \
src/engine_loop/one_philo_case.c \

# -=-=-=-=-    OBJECTIVES -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=#

OBJS = $(SRCS:src/%.c=obj/%.o)
DEPS = $(OBJS:.o=.d)

# -=-=-=-=-    TARGETS -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=- #

all: $(NAME)

$(NAME): $(OBJS)
	@echo "Linking $@"
	@$(CC) $(OBJS) -o $@
	@echo "$(GREEN)Correctly Compiled$(RESET)"

custom: all clean
	@echo "$(BLUE)Build done and objects cleaned$(RESET)"

obj/%.o: src/%.c
	@mkdir -p $(dir $@)
	@echo "$(BLUE)Compiling... $<$(RESET)"
	@$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@
	@clear

-include $(DEPS)

# -=-=-=-=-    CLEAN -=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=#

clean:
	@rm -rf obj
	@echo "$(BOLD)$(RED)Objects removed$(RESET)"

fclean: clean
	@rm -f $(NAME)
	@echo "$(RED)Exectuable removed$(RESET)"

re: fclean all

debug: CFLAGS += -D DEBUG_MODE
debug: re custom

.PHONY: all clean fclean re debug