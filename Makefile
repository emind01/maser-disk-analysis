NAME = maser

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude
LDLIBS = -lm

BUILD_DIR = build
MAIN_OBJ = $(BUILD_DIR)/src/main.o
DYNAMICS_OBJ = $(BUILD_DIR)/src/dynamics.o
OBJ = $(MAIN_OBJ) $(DYNAMICS_OBJ)

PHYSICS_TESTS = test_epicyclic test_temperature test_sound_speed \
                test_toomre_temperature
DIAGNOSTICS = test_keplerian test_mestel test_toomre test_ngc4258
TEST_PROGRAMS = $(PHYSICS_TESTS) $(DIAGNOSTICS)
TEST_BINS = $(addprefix $(BUILD_DIR)/tests/,$(PHYSICS_TESTS))
DIAGNOSTIC_BINS = $(addprefix $(BUILD_DIR)/tests/,$(DIAGNOSTICS))
TEST_OBJ = $(addsuffix .o,$(TEST_BINS) $(DIAGNOSTIC_BINS))
DEP = $(OBJ:.o=.d) $(TEST_OBJ:.o=.d)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(TEST_BINS) $(DIAGNOSTIC_BINS): %: %.o $(DYNAMICS_OBJ)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(TEST_PROGRAMS): %: $(BUILD_DIR)/tests/%

test: $(TEST_BINS)
	@for test in $(TEST_BINS); do ./$$test || exit 1; done

diagnostics: $(DIAGNOSTIC_BINS)
	@for diagnostic in $(DIAGNOSTIC_BINS); do ./$$diagnostic || exit 1; done

clean:
	rm -f $(OBJ) $(TEST_OBJ) $(DEP) src/*.o

fclean: clean
	rm -f $(NAME) $(TEST_BINS) $(DIAGNOSTIC_BINS) $(TEST_PROGRAMS) \
		test_keplerian_csv test_csv_reader test_reference test_all_galaxies

re: fclean
	$(MAKE) all

-include $(DEP)

.PHONY: all clean fclean re test diagnostics $(TEST_PROGRAMS)
