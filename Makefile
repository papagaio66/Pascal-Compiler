
OBJS=scanner.o parser.o ast.o interpreter.o printAbsTree.o
INTERM=scanner.c parser.c parser.h
PROGRAM=./interpreter
CFLAGS=-g -Wall -Wextra

all: $(PROGRAM)

scanner.c: scanner.flex parser.h
	flex -o scanner.c scanner.flex

parser.c parser.h: parser.bison
	bison --defines=parser.h -o parser.c parser.bison

$(PROGRAM): $(OBJS)
	$(CC) -o $(PROGRAM) $(OBJS)
clean:
	rm -f $(PROGRAM) $(OBJS) $(INTERM)

test:
	$(PROGRAM) ./tests/t1.txt

testall: $(PROGRAM)
	$(PROGRAM) ./tests/t1.txt && $(PROGRAM) ./tests/t2.txt && $(PROGRAM) ./tests/t3.txt && $(PROGRAM) ./tests/t4.txt && $(PROGRAM) ./tests/t5.txt
