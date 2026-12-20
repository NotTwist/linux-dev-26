CFLAGS = -Wall -fPIC
GENERATES = prog prog-a prog-so liboutput_static.a liboutput.so
TRASH = *.o *.out

.PHONY: all test clean

all: liboutput_static.a liboutput.so prog prog-a prog-so

prog.o fun.o: outlib.h

liboutput_static.a: fun.o const.o
	ar -rcs $@ $^

liboutput.so: fun.o const.o
	$(CC) -shared $^ -o $@

prog: prog.o fun.o const.o
	$(CC) $^ -o $@

prog-a: prog.o liboutput_static.a
	$(CC) -L. $< -loutput_static -o $@

prog-so: prog.o liboutput.so
	$(CC) -L. $< -loutput -o $@

test: all
	./prog > prog.0.out 2>&1
	./prog-a > prog-a.0.out 2>&1
	LD_LIBRARY_PATH=. ./prog-so > prog-so.0.out 2>&1
	cmp prog.0.out prog-a.0.out && cmp prog.0.out prog-so.0.out
	./prog one > prog.1.out 2>&1
	./prog-a one > prog-a.1.out 2>&1
	LD_LIBRARY_PATH=. ./prog-so one > prog-so.1.out 2>&1
	cmp prog.1.out prog-a.1.out && cmp prog.1.out prog-so.1.out
	./prog one two three > prog.3.out 2>&1
	./prog-a one two three > prog-a.3.out 2>&1
	LD_LIBRARY_PATH=. ./prog-so one two three > prog-so.3.out 2>&1
	cmp prog.3.out prog-a.3.out && cmp prog.3.out prog-so.3.out

clean:
	rm -f $(TRASH) $(GENERATES)
