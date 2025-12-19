CC = epiclang
CFLAGS = -Wall -gc3 -Wextra -I.
LDFLAGS = -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio

NAME = my_radar

SRC = my_radar.c \
	lib/display_functions.c \
	lib/basics_functions.c  \
	lib/game_functions.c \
	lib/circles_handling.c  \
	lib/parse_file.c \
	lib/background.c \
	lib/tower.c \
	lib/parse_towers.c \
	lib/parse_aircraft.c \
	lib/aircraft.c \
	lib/create_aircraft.c \
	lib/rotation.c

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(SRC) -o $(NAME) $(LDFLAGS) -I include -lm

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
