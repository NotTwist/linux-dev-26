.RECIPEPREFIX = >

CC = cc
CFLAGS = -Wall -Wextra -Wpedantic
LDLIBS = -lncursesw

.PHONY: all clean

all: Show

Show: Show.c
>$(CC) $(CFLAGS) Show.c -o Show $(LDLIBS)

clean:
>rm -f Show
