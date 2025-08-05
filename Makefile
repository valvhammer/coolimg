#CC = clang # POSIX
CC = x86_64-w64-mingw32-gcc # Windows
CFLAGS = -Wall -Wextra -ggdb -DPLATFORM_DESKTOP -Iext/raylib/src # Both 
#CFLAGS += -D_GLFW_X11 # POSIX
CFLAGS += -mwindows # Windows
LDFLAGS = -lm -L. -l:libraylib.a -lopengl32 -lkernel32 -lgdi32 -luser32 -lshell32 -lwinmm # Windows
#LDFLAGS = -lm -L. -l:libraylib.a -lGL # POSIX

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

RAYSRC = $(wildcard ext/raylib/src/*.c)
RAYOBJ = $(RAYSRC:.c=.o)

all: coolimg


coolimg: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

raylib: CFLAGS += -Iext/raylib/src/external/glfw
raylib: $(RAYOBJ)
	ar rcs libraylib.a $(RAYOBJ)

%.o: %.c
	$(CC) -c -o $@ $< $(CFLAGS)

clean:
	rm -rf $(OBJ) ./coolimg ./coolimg.exe libraylib.a $(RAYOBJ)
