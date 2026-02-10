#------COLOURS------#
DEF_COLOR='\033[0;39m'
BLACK='\033[0;30m'
RED='\033[1;91m'
GREEN='\033[1;92m'
YELLOW='\033[0;93m'
BLUE='\033[0;94m'
MAGENTA='\033[0;95m'
CYAN='\033[0;96m'
GRAY='\033[0;90m'
WHITE='\033[0;97m'

# --------PROGRAM NAME--------- #
NAME = philo


# --------HEADER--------- #
HEADER = -I ./header/

# ---------DIRECTORIES & PATH--------- #
SRC_DIR = ./src/
OBJ_DIR = ./obj/
LIB_PHILO = ./obj/libphilo.a

# --------COMMANDS-------- #
CC = gcc
CFLAGS = -Wall -Wextra -Werror
DATA_RACE = -fsanitize=thread
RM = rm -rf
AR = ar rcs

# -------FILES--------#
SRC_FILES = main.c \
			check_error.c \
			init.c \
			utils.c \
			routine.c \
			action.c \
			monitor.c \
			action_helper.c \

OBJ_FILES = $(addprefix $(OBJ_DIR), $(SRC_FILES:.c=.o))

#-----RULES-----#
all : $(NAME)

$(NAME) : $(OBJ_DIR) $(OBJ_FILES)
	@echo ${GREEN}"--------- Compiling Files ----------"${DEF_COLOR}
	@$(AR) $(LIB_PHILO) $(OBJ_FILES)
	@$(CC) $(CFLAGS) $(HEADER) $(LIB_PHILO) -o $(NAME)
	@echo ${GREEN}"------- 🎉 Files had been compiled 🎉 -------- "${DEF_COLOR}
	@echo ${GREEN}"-------- Your File Name is :"${DEF_COLOR}${RED}" $(NAME)"${DEF_COLOR}${GREEN}" --------"$(DEF_COLOR)

clean :
	@echo ${YELLOW}"-------- 🧹 Grandma is trying to clean your files 🧹 -------"${DEF_COLOR}
	@$(RM) $(LIB_PHILO)
	@$(RM) $(OBJ_DIR)
	@echo ${YELLOW}"-------- ❌ All Object Files Had Been Cleaned ❌ --------"${DEF_COLOR}

fclean : clean
	@$(RM) $(NAME)
	@echo ${YELLOW}"-------- ❌ All Object Files and Program Had Been Removed ❌ --------"${DEF_COLOR}

re : fclean all

$(OBJ_DIR)%.o : $(SRC_DIR)%.c
	@$(CC) $(CFLAGS) $(HEADER) -c $< -o $@

$(OBJ_DIR) :
	@mkdir -p $(OBJ_DIR)

norm :
	@norminette $(SRC_DIR)
	@norminette header/

# The philosopher should not eat and should die.
test1 : all
	./philo 1 800 200 200

# No philosopher should die.
test2 : all
	./philo 5 800 200 200

# No philosopher should die and the simulation should stop when every philosopher has eaten at least 7 times.
test3 : all
	./philo 5 800 200 200 7

# No philosopher should die.
test4 : all
	./philo 4 410 200 200

# One philosopher should die.
test5 : all
	./philo 4 310 200 100

.PHONY : all clean fclean re

