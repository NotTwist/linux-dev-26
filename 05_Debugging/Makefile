CFLAGS = -Wall -Wextra -O0 -g
GENERATES = range out1.txt out2.txt

.PHONY: all test clean

all: range

range: range.c
	$(CC) $(CFLAGS) $< -o $@

test: range
	gdb --batch --quiet -x script1.gdb ./range | grep '^@@@' > out1.txt
	cmp out1.txt expected1.txt
	gdb --batch --quiet -x script2.gdb ./range | grep '^@@@' > out2.txt
	cmp out2.txt expected2.txt

clean:
	rm -f $(GENERATES)
