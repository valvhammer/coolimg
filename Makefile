CC = clang # POSIX
CC = x86_64-w64-mingw32-gcc # Windows
CFLAGS = -Wall -Wextra -ggdb # Both
CFLAGS += -Iext/raylib/src -mwindows # Windows
LDFLAGS = -lm -L. -l:raylib.dll -lopengl32 -lkernel32 -lgdi32 -luser32 -lshell32 # Windows
#LDFLAGS = -lm -L/usr/local/lib -l:libraylib.a -lGL # POSIX

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

all: coolimg

coolimg: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)


%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS)


clean:
	rm -rf $(OBJ) ./coolimg ./coolimg.exe
