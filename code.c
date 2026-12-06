#include <stdio.h>
#include <stdlib.h>
#include "code.h"

int temp_count = 0, label_count = 0;

InstrList code;
int nCode = 0;

int newTemp() {
  return temp_count++;
}

int newLabel() {
  return label_count++;
}

static Instr* mkInstr(Opcode op, Addr a1, Addr a2, Addr a3) {
  Instr* i = (Instr*) calloc(1, sizeof(Instr));   // Reserva memoria para uma instrucao e guarda o endereco em i
  if (!i) { //calloc devolde NULL se nao tiver espaco
    fprintf(stderr, "Out of memory!\n");
    exit(1);
  }
  i->opcode = op;
  i->arg1 = a1;
  i->arg2 = a2;
  i->arg3 = a3;
  return i;
}

Instr* mkMove(Addr dest, Addr src) {
  return mkInstr(I_MOVE, dest, src, 0);
}

Instr* mkMoveI(Addr dest, int n) {
  return mkInstr(I_MOVEI, dest, (Addr) n, 0);
}

Instr* mkOp(Opcode op, Addr dest, Addr a, Addr b) {
  return mkInstr(op, dest, a, b);
}

void emit(Instr* i) {
  if (nCode >= MAX_INSTRUCTIONS) {
    fprintf(stderr, "Code buffer full\n");
    exit(1);
  }
  code[nCode++] = i; //guarda 1 em code[ncode] e depois inc ncode
}

static char opSymbol(Opcode op) { //vai facilitar o print e pode ser reaproveitado
  switch (op) {
    case I_ADD: return '+';
    case I_SUB: return '-';
    case I_MUL: return '*';
    case I_DIV: return '/';
    default: return '?';
  }
}

void printInstr(Instr* i) {
  switch (i->opcode) {
    case I_MOVE :
      printf("t%ld := t%ld\n", (long) i->arg1, (long) i->arg2);
      break;
    case I_MOVEI:
      printf("t%ld := %ld\n", (long) i->arg1, (long) i->arg2);
      break;
    case I_ADD:
    case I_SUB:
    case I_MUL:
    case I_DIV:
      printf("t%ld := t%ld %c t%ld\n", (long) i->arg1, (long) i->arg2,
        opSymbol(i->opcode), (long) i->arg3);
      break;
    default:
      printf("Unknown instruction!\n");
  }
}

void printListIntrs(InstrList lst, int n) {
  for (int k = 0; k < n; k++)
    printInstr(lst[k]);
}

//-------------------------MIPS-------------------------


#define NREGS 18
static const char* regName(Addr t) {
  static const char* names[NREGS] = {
    "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6", "$t7",
    "$s0", "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7",
    "$t8", "$t9"
  };
  if (t < 0 || t >= NREGS) {
    fprintf(stderr, "Too many temporaries for the available MIPS registers!\n");
    exit(1);
  }
  return names[t];
}

// Instrução MIPS de uma operação aritmética.
static const char* mipsOp(Opcode op) {
  switch (op) {
    case I_ADD: return "add";
    case I_SUB: return "sub";
    case I_MUL: return "mul";
    case I_DIV: return "div";
    default:    return "???";
  }
}

void printMIPS(FILE* out, InstrList l, int n) {
  fprintf(out, "\t.text\n\t.globl main\nmain:\n");
  for (int k = 0; k < n; k++) {
    Instr* i = l[k];
    switch (i->opcode) {
      case I_MOVE:
        fprintf(out, "\tmove %s, %s\n", regName(i->arg1), regName(i->arg2));
        break;
      case I_MOVEI:
        fprintf(out, "\tli %s, %ld\n", regName(i->arg1), (long) i->arg2);
        break;
      case I_ADD:
      case I_SUB:
      case I_MUL:
      case I_DIV:
        fprintf(out, "\t%s %s, %s, %s\n", mipsOp(i->opcode),
                regName(i->arg1), regName(i->arg2), regName(i->arg3));
        break;
      default:
        fprintf(out, "\t# unknown instruction\n");
    }
  }
  fprintf(out, "\tli $v0, 10\n\tsyscall\n");   // exit
}