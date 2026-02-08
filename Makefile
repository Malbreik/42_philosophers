NAME = philo

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
SRCS = main.c parse.c parse2.c init.c init2.c cleanup.c threads.c monitor.c \
       actions.c actions2.c utils.c utils2.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c philo.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
