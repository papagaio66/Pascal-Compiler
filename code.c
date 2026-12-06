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

static Instr* mkInstr(Opcode op, Addr a1, Addr a2, Addr a3, Addr a4, Addr a5) {
  Instr* i = (Instr*) calloc(1, sizeof(Instr));   // Reserva memoria para uma instrucao e guarda o endereco em i
  if (!i) { //calloc devolde NULL se nao tiver espaco
    fprintf(stderr, "Out of memory!\n");
    exit(1);
  }
  i->opcode = op;
  i->arg1 = a1;
  i->arg2 = a2;
  i->arg3 = a3;
  i->arg4 = a4;
  i->arg5 = a5;
  return i;
}

Instr* mkMove(Addr dest, Addr src) {
  return mkInstr(I_MOVE, dest, src, 0, 0, 0);
}

Instr* mkMoveI(Addr dest, int n) {
  return mkInstr(I_MOVEI, dest, (Addr) n, 0, 0, 0);
}

Instr* mkOp(Opcode op, Addr dest, Addr a, Addr b) {
  return mkInstr(op, dest, a, b, 0, 0);
}

Instr* mkLabel(Addr label) {
  return mkInstr(I_LABEL, label, 0, 0, 0, 0);
}

Instr* mkJump(Addr label) {
  return mkInstr(I_JUMP, label, 0, 0, 0, 0);
}

Instr* mkCond(Addr a, Relop rel, Addr b, Addr lt, Addr lf) {
  return mkInstr(I_COND, a, (Addr) rel, b, lt, lf);
}

Instr* mkWrite(Addr src) {
  return mkInstr(I_WRITE, src, 0, 0, 0, 0);
}

Instr* mkRead(Addr dest) {
  return mkInstr(I_READ, dest, 0, 0, 0, 0);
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

static const char* relSymbol(Relop r) { //simbolo de uma comparacao
  switch (r) {
    case R_EQ:  return "=";
    case R_NEQ: return "<>";
    case R_LT:  return "<";
    case R_GT:  return ">";
    case R_LE:  return "<=";
    case R_GE:  return ">=";
    default:    return "?";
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
    case I_LABEL:
      printf("LAB L%ld\n", (long) i->arg1);
      break;
    case I_JUMP:
      printf("GOTO L%ld\n", (long) i->arg1);
      break;
    case I_COND:
      printf("IF t%ld %s t%ld THEN L%ld ELSE L%ld\n", (long) i->arg1,
        relSymbol((Relop) i->arg2), (long) i->arg3, (long) i->arg4, (long) i->arg5);
      break;
    case I_WRITE:
      printf("WRITE t%ld\n", (long) i->arg1);
      break;
    case I_READ:
      printf("READ t%ld\n", (long) i->arg1);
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

static const char* branchOp(Relop r) {
  switch (r) {
    case R_EQ:  return "beq";
    case R_NEQ: return "bne";
    case R_LT:  return "blt";
    case R_GT:  return "bgt";
    case R_LE:  return "ble";
    case R_GE:  return "bge";
    default:    return "???";
  }
}

static Relop negateRel(Relop r) {
  switch (r) {
    case R_EQ:  return R_NEQ;
    case R_NEQ: return R_EQ;
    case R_LT:  return R_GE;
    case R_GT:  return R_LE;
    case R_LE:  return R_GT;
    case R_GE:  return R_LT;
    default:    return r;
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
      case I_LABEL:
        fprintf(out, "L%ld:\n", (long) i->arg1);
        break;
      case I_JUMP:
        fprintf(out, "\tj L%ld\n", (long) i->arg1);
        break;
      case I_COND: {
        // IF a rel b THEN lt ELSE lf: se a instrução seguinte for LAB lf ou LAB lt,
        // basta um salto condicional (o outro destino "cai" na instrução seguinte).
        Relop rel = (Relop) i->arg2;
        Instr* next = (k + 1 < n) ? l[k + 1] : NULL;
        int nextIsLabel = next != NULL && next->opcode == I_LABEL;
        if (nextIsLabel && next->arg1 == i->arg5) {          // segue-se lf
          fprintf(out, "\t%s %s, %s, L%ld\n", branchOp(rel),
                  regName(i->arg1), regName(i->arg3), (long) i->arg4);
        } else if (nextIsLabel && next->arg1 == i->arg4) {   // segue-se lt: salta para lf se for falsa
          fprintf(out, "\t%s %s, %s, L%ld\n", branchOp(negateRel(rel)),
                  regName(i->arg1), regName(i->arg3), (long) i->arg5);
        } else {                                             // caso geral: dois saltos
          fprintf(out, "\t%s %s, %s, L%ld\n", branchOp(rel),
                  regName(i->arg1), regName(i->arg3), (long) i->arg4);
          fprintf(out, "\tj L%ld\n", (long) i->arg5);
        }
        break;
      }
      case I_WRITE:                                          // print_int + mudanca de linha
        fprintf(out, "\tmove $a0, %s\n\tli $v0, 1\n\tsyscall\n", regName(i->arg1));
        fprintf(out, "\tli $a0, 10\n\tli $v0, 11\n\tsyscall\n");
        break;
      case I_READ:                                           // read_int
        fprintf(out, "\tli $v0, 5\n\tsyscall\n\tmove %s, $v0\n", regName(i->arg1));
        break;
      default:
        fprintf(out, "\t# unknown instruction\n");
    }
  }
  fprintf(out, "\tli $v0, 10\n\tsyscall\n");   // exit
}