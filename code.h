// Codigo intermedio de tres enderecos
#ifndef CODE_H
#define CODE_H
#include <stdint.h> //Para o intptr
#define MAX_INSTRUCTIONS 1000

typedef intptr_t Addr; //inteiro com tamanho suficiente para guardar um apontador

typedef enum {
  I_MOVE,    // arg1 := arg2          (temp := temp)
  I_MOVEI,   // arg1 := arg2          (temp := número)
  I_ADD,     // arg1 := arg2 + arg3   (temp := temp + temp)
  I_SUB,     // arg1 := arg2 - arg3
  I_MUL,     // arg1 := arg2 * arg3
  I_DIV      // arg1 := arg2 / arg3
} Opcode; //para cada tipo de Instrução

typedef struct {
  Opcode opcode;
  Addr arg1, arg2, arg3; //argumentos (podemos add mais)
} Instr;

typedef Instr* InstrList[MAX_INSTRUCTIONS]; //tipo array de Instr

extern InstrList code; //array de instr
extern int nCode; //numero de instrucoes em code.(proximo pos livre)

void emit(Instr* i); // coloca i no fim do arr

Instr* mkMove(Addr dest, Addr src);                    // (tdest)dest := (tsrc)src
Instr* mkMoveI(Addr dest, int n);                      // (tdest)dest := (num)n
Instr* mkOp(Opcode op, Addr dest, Addr a, Addr b);     // dest := a op b

void printInstr(Instr* i);
void printListIntrs(InstrList lst, int n); //imprime as n primeiras instruções de l

void printMIPS(FILE* out, InstrList l, int n); //imprime codigo MIPS

int newTemp(void);
int newLabel(void);

#endif