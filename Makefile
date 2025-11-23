CC = gcc
CFLAGS = -O2 -Wall -Wextra -std=c11
LDFLAGS = -lOpenCL -lm

SRC = src/directory_scanner.c src/image_io.c src/main.c src/opencl_utils.c src/processor.c
OBJ = $(SRC:.c=.o)
BIN = build/grayscale_converter

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $(BIN) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(BIN)
