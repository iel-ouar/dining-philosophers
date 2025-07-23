NAME = philo
CFLAGS = -Wall -Wextra -Werror -g
RM = rm -rf
SRC = create_threads.c	main.c	monitor_2.c	monitor.c	parsing_and_intilal_data.c	philo_routine_2.c	philo_routine_3.c\
		philo_routine.c	tools1.c	tools2.c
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