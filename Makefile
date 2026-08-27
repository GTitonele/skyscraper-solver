NAME = skyscraper

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = main.c \
       board.c \
       check.c \
       parser.c \
       solver.c \
       visibility.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c skyscraper.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re