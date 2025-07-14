NAME = philo
CFLAGS = -Wall -Wextra -Werror -g 
RM = rm -rf
SRC = main.c
OBJ = $(SRC:.c=.o)

all : $(NAME)

$(NAME) : $(OBJ)
	cc $(CFLAGS) $(OBJ) -o $(NAME)

clean :
	$(RM) $(OBJ)
fclean : clean
	$(RM) $(NAME)
re : fclean all

.SECONDARY : $(OBJ)
.PHONY : clean