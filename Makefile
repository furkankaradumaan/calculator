CC = gcc
CFLAGS = -Wall -Wextra -g -Iheaders

MODULES = parser evaluator lexer utils reader tokenizer
TARGET = program
OBJ_DIR = obj

SRCS = $(wildcard *.c) $(foreach dir, $(MODULES), $(wildcard $(dir)/*.c))

OBJS = $(patsubst %.c, $(OBJ_DIR)/%.o, $(SRCS))

DEPS = $(wildcard headers/*.h)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

$(OBJ_DIR)/%.o: %.c $(DEPS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)
