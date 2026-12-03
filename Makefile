
CC = cc
CFLAGS = -Wall -Werror -Wextra

AR = ar
ARFLAGS = rcs
RM = rm -f

NAME = get_next_line.a

SOURCES = get_next_line_utils.c \
          get_next_line.c \

OBJECTS = $(SOURCES:.c=.o)

all: $(NAME)

$(NAME): $(OBJECTS)
	$(AR) $(ARFLAGS) $@ $^

%.o: %.c Makefile get_next_line.h
	$(CC) $(CFLAGS) -I. -c $< -o $@

clean:
	$(RM) $(OBJECTS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
