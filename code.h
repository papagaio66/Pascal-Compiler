// Codigo intermedio de tres enderecos
#ifndef CODE_H
#define CODE_H
#include <stdio.h>  //FILE (printMIPS)
#include <stdint.h> //Para o intptr
#define MAX_INSTRUCTIONS 1000

typedef intptr_t Addr; //inteiro com tamanho suficiente para guardar um apontador

typedef enum {
  I_MOVE,    // arg1 := arg2          (temp := temp)
  I_MOVEI,   // arg1 := arg2          (temp := número)
  I_ADD,     // arg1 := arg2 + arg3   (temp := temp + temp)
  I_SUB,     // arg1 := arg2 - arg3
  I_MUL,     // arg1 := arg2 * arg3
  I_DIV,     // arg1 := arg2 / arg3
  I_MOD,     // arg1 := arg2 mod arg3  (resto da divisao inteira)
  I_LABEL,   // LAB arg1  (define a etiqueta arg1)
  I_JUMP,    // GOTO arg1 (salta para a etiqueta arg1)
  I_COND,    // IF arg1 arg2 arg3 THEN arg4 ELSE arg5   (arg2 e um Relop)
  I_WRITE,   // WRITE arg1            (escreve o inteiro em arg1 e muda de linha)
  I_READ,    // READ arg1             (le um inteiro para arg1)
  I_MOVEF,   // arg1 := real          (temp real := constante real, guardada em Instr.real)
  I_FADD,    // arg1 := arg2 + arg3   (reais)
  I_FSUB,    // arg1 := arg2 - arg3   (reais)
  I_FMUL,    // arg1 := arg2 * arg3   (reais)
  I_FDIV,    // arg1 := arg2 / arg3   (divisao real)
  I_I2F      // arg1 := real(arg2)    (converte o inteiro em arg2 para real)
} Opcode;    //para cada tipo de Instrucao

typedef enum { 
  R_EQ,
  R_NEQ,
  R_LT,
  R_GT,
  R_LE,
  R_GE
} Relop;

typedef struct {
  Opcode opcode;
  Addr arg1, arg2, arg3, arg4, arg5; //argumentos (podemos add mais)
  double real;                       //constante real (so usada por I_MOVEF)
} Instr;

typedef Instr* InstrList[MAX_INSTRUCTIONS]; //tipo array de Instr

extern InstrList code; //array de instr
extern int nCode; //numero de instrucoes em code.(proximo pos livre)

void emit(Instr* i); // coloca i no fim do arr

Instr* mkMove(Addr dest, Addr src);                    // (tdest)dest := (tsrc)src
Instr* mkMoveI(Addr dest, int n);                      // (tdest)dest := (num)n
Instr* mkOp(Opcode op, Addr dest, Addr a, Addr b);     // dest := a op b
Instr* mkLabel(Addr label);                             // LAB label
Instr* mkJump(Addr label);                             // GOTO label
Instr* mkCond(Addr a, Relop rel, Addr b, Addr lt, Addr lf);// IF a rel b THEN lt ELSE lf
Instr* mkWrite(Addr src);                              // WRITE src
Instr* mkRead(Addr dest);                              // READ dest
Instr* mkMoveF(Addr dest, double v);                   // (treal)dest := (real)v
Instr* mkI2F(Addr dest, Addr src);                     // (treal)dest := real((tint)src)

void printInstr(Instr* i);
void printListIntrs(InstrList lst, int n); //imprime as n primeiras instruções de l

void printMIPS(FILE* out, InstrList l, int n); //imprime codigo MIPS

int newTemp(void);       // novo temporario inteiro
int newTempReal(void);   // novo temporario real
int tempIsReal(Addr t);  // 1 se o temporario t e real
int newLabel(void);

#endif