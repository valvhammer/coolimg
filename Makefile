CC = clang
CFLAGS = -Wall -Wextra -ggdb
#CFLAGS += -I/home/hammer/dev/thirdparty/raylib/src
#LDFLAGS = -lm -L. -l:raylib.dll 
LDFLAGS = -lm -L/usr/local/lib -l:libraylib.a -lGL

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

all: coolimg

coolimg: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)


%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS)


clean:
	rm -rf $(OBJ) ./coolimg
