
OBJS=scanner.o parser.o ast.o interpreter.o printAbsTree.o\
     types.o symbol_table.o semantic.o code.o compileAbsTree.o

INTERM=scanner.c parser.c parser.h out.s
PROGRAM=./interpreter
CFLAGS=-g -Wall -Wextra

all: $(PROGRAM)

scanner.c: scanner.flex parser.h
	flex -o scanner.c scanner.flex

parser.c parser.h: parser.bison
	bison --defines=parser.h -o parser.c parser.bison

types.o: types.h

symbol_table.o: symbol_table.h types.h

semantic.o: semantic.c semantic.h ast.h types.h symbol_table.h parser.h


$(PROGRAM): $(OBJS)
	$(CC) -o $(PROGRAM) $(OBJS)
clean:
	rm -f $(PROGRAM) $(OBJS) $(INTERM)

test:
	$(PROGRAM) ./tests/t1.txt

testall: $(PROGRAM)
	$(PROGRAM) ./tests/t1.txt && $(PROGRAM) ./tests/t2.txt && $(PROGRAM) ./tests/t3.txt && $(PROGRAM) ./tests/t4.txt && $(PROGRAM) ./tests/t5.txt
