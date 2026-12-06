
OBJS=scanner.o parser.o ast.o interpreter.o printAbsTree.o\
     types.o symbol_table.o semantic.o code.o compileAbsTree.o

INTERM=scanner.c parser.c parser.h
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

code.o: code.c code.h

compileAbsTree.o: compileAbsTree.c compileAbsTree.h code.h ast.h parser.h semantic.h types.h symbol_table.h

interpreter.o: interpreter.c ast.h parser.h semantic.h code.h compileAbsTree.h

printAbsTree.o: printAbsTree.c ast.h parser.h

$(PROGRAM): $(OBJS)
	$(CC) -o $(PROGRAM) $(OBJS)
clean:
	rm -f $(PROGRAM) $(OBJS) $(INTERM) out.s

test:
	$(PROGRAM) ./tests/t14.txt

# corre todos os testes (um erro num teste nao interrompe os seguintes)
testall: $(PROGRAM)
	@for n in 1 2 3 4 5 6 7 8 9 10 11 12 13 14; do \
	  echo "=================== tests/t$$n.txt"; \
	  $(PROGRAM) ./tests/t$$n.txt tests/t$$n.s; echo "[exit $$?]"; \
	done

.PHONY: all clean test testall