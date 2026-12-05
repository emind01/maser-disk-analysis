NAME = maser

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude

SRC = src/main.c src/dynamics.c
OBJ = $(SRC:.c=.o)

TEST_NAMES = test_keplerian test_mestel test_epicyclic \
             test_keplerian_csv test_toomre
TEST_SRCS = src/dynamics.c

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -lm -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_NAMES): %: tests/%.c $(TEST_SRCS)
	$(CC) $(CFLAGS) $^ -lm -o $@

test: test_keplerian test_mestel test_epicyclic test_toomre
	./test_keplerian
	./test_mestel
	./test_epicyclic
	./test_toomre

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME) $(TEST_NAMES)

re: fclean all

.PHONY: all clean fclean re test
