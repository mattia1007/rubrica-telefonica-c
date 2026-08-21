CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -Iinclude
SRC     = src/main.c src/contact.c src/list.c src/search.c src/file_manager.c
OBJ     = $(SRC:.c=.o)
TARGET  = rubrica

TEST_SRC = tests/test_contacts.c src/contact.c src/list.c src/search.c
TEST_BIN = test_runner

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(TEST_SRC)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(OBJ) $(TARGET) $(TEST_BIN)

.PHONY: all test clean
