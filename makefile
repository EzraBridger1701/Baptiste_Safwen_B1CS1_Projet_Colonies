# make              : compile le programme principal (src/main.c)
# make test-partN   : compile et lance les tests de la partie N
# make SANITIZE=1 test-partN : idem, avec AddressSanitizer
CC ?= gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -g -Iheaders -Itests/unity
ifdef SANITIZE
CFLAGS += -fsanitize=address -fno-omit-frame-pointer
endif

SRC = $(wildcard src/*.c)
LIB = $(filter-out src/main.c,$(SRC))
UNITY = tests/unity/unity.c

main: $(SRC) $(wildcard headers/*.h)
	$(CC) $(CFLAGS) $(SRC) -o main

test_part%: $(LIB) $(UNITY) $(wildcard headers/*.h) FORCE
	$(CC) $(CFLAGS) $(LIB) $(UNITY) $(wildcard tests/part$*/*.c) -o $@

test-part%: test_part%
	./test_part$*

clean:
	rm -rf main test_part* *.dSYM

FORCE:
.PHONY: clean FORCE
.PRECIOUS: test_part%
