NAME = maser

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude
LDLIBS = -lm

SRC = src/main.c src/dynamics.c
OBJ = $(SRC:.c=.o)

PHYSICS_TESTS = test_keplerian test_mestel test_epicyclic \
                test_keplerian_csv test_toomre test_ngc4258

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDLIBS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(PHYSICS_TESTS): %: tests/%.c src/dynamics.c
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@

test: $(PHYSICS_TESTS)
	@for test in $(PHYSICS_TESTS); do ./$$test || exit 1; done

clean:
	rm -f src/*.o

fclean: clean
	rm -f $(NAME) $(PHYSICS_TESTS) \
		test_csv_reader test_reference test_all_galaxies

re: fclean all

.PHONY: all clean fclean re test