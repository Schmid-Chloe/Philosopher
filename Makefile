NAME = philo
CC = cc
CFLAGS = -Wall -Wextra -Werror 
RM = rm -f

SRC = parsing/parsing.c \
	  parsing/parsing2.c \
	  parsing/utils.c \
	  src/fork.c \
	  src/monitor.c \
	  src/routine.c \
	  src/utils.c \
	  utils/init_data.c \
	  utils/init_philo.c \
	  utils/utils.c \
	  main.c \

OBJ = $(SRC:.c=.o)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ)

all: $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
