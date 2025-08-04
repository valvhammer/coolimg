CC = clang
CFLAGS = -Wall -Wextra -ggdb
LDFLAGS = -lm -L/usr/local/lib -l:libraylib.a

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

all: coolimg

coolimg: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)


%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS)


clean:
	rm -rf $(OBJ) ./coolimg
