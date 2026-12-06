NAME = maser

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude

SRC = src/main.c src/dynamics.c src/csv_reader.c
OBJ = $(SRC:.c=.o)

PHYSICS_TESTS = test_keplerian test_mestel test_epicyclic \
             test_keplerian_csv test_toomre

TEST_NAMES = $(PHYSICS_TESTS) test_csv_reader

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -lm -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(PHYSICS_TESTS): %: tests/%.c src/dynamics.c
	$(CC) $(CFLAGS) $^ -o $@

test_csv_reader: tests/test_csv_reader.c src/csv_reader.c
	$(CC) $(CFLAGS) $^ -o $@

test_all_galaxies: tests/test_all_galaxies.c src/dynamics.c src/csv_reader.c
	$(CC) $(CFLAGS) $^ -lm -o $@

test: $(filter-out test_keplerian_csv,$(TEST_NAMES))
	./test_keplerian
	./test_mestel
	./test_epicyclic
	./test_toomre
	./test_csv_reader

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME) $(TEST_NAMES)

re: fclean all

.PHONY: all clean fclean re test
