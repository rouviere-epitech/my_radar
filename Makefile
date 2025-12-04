CC = epiclang
CFLAGS = -Wall -gc3 -Wextra -I.
LDFLAGS = -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio

NAME = my_radar

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) my_radar.c -o $(NAME) $(LDFLAGS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
