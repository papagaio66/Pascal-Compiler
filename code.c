#include <stdio.h>
#include <stdlib.h>
#include "code.h"

int temp_count = 0, label_count = 0;

InstrList code;
int nCode = 0;

// Tipo de cada temporario: 0 = inteiro, 1 = real.
#define MAX_TEMPS 4096
static char realTemp[MAX_TEMPS];

static int newTempKind(int isReal) {
  if (temp_count >= MAX_TEMPS) {
    fprintf(stderr, "Too many temporaries!\n");
    exit(1);
  }
  realTemp[temp_count] = (char) isReal;
  return temp_count++;
}

int newTemp() {
  return temp_count++;
}

int newTempReal() {
  return newTempKind(1);
}

int tempIsReal(Addr t) {
  return t >= 0 && t < temp_count && realTemp[t];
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

Instr* mkMoveF(Addr dest, double v) {
  Instr* i = mkInstr(I_MOVEF, dest, 0, 0, 0, 0);
  i->real = v;
  return i;
}

Instr* mkI2F(Addr dest, Addr src) {
  return mkInstr(I_I2F, dest, src, 0, 0, 0);
}

void emit(Instr* i) {
  if (nCode >= MAX_INSTRUCTIONS) {
    fprintf(stderr, "Code buffer full\n");
    exit(1);
  }
  code[nCode++] = i; //guarda 1 em code[ncode] e depois inc ncode
}

static const char* opSymbol(Opcode op) { //vai facilitar o print e pode ser reaproveitado
  switch (op) {
    case I_ADD: return "+";
    case I_SUB: return "-";
    case I_MUL: return "*";
    case I_DIV: return "div";
    case I_MOD: return "mod";
    default: return "?";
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
    case I_MOD:
      printf("t%ld := t%ld %s t%ld\n", (long) i->arg1, (long) i->arg2,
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
/*
 * Register allocation for the virtual temporaries used by the three-address
 * code.  The allocator follows the liveness/interference/graph-colouring
 * algorithm from Aula 14.  Values that cannot be coloured are spilled to the
 * stack.  Three registers from the project's original register pool ($t7-$t9)
 * are reserved as short-lived scratch registers for spilled values.
 */
#define TOTAL_TEMP_REGS 18
#define NSCRATCH 3
#define NREGS (TOTAL_TEMP_REGS - NSCRATCH)
#define NO_REGISTER (-1)

/* The original 18-register pool is split into 15 allocatable + 3 scratch. */
static const char* mipsRegisters[NREGS] = {
  "$t0", "$t1", "$t2", "$t3", "$t4", "$t5", "$t6",
  "$s0", "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7"
};

static const char* scratchRegisters[NSCRATCH] = { "$t7", "$t8", "$t9" };

typedef struct {
  int* colour;       /* physical register index, or NO_REGISTER if spilled */
  int* spillSlot;    /* stack slot index, or NO_REGISTER if not spilled */
  int spillCount;
  int temporaryCount;
} RegisterAllocation;

static void allocationError(const char* message) {
  fprintf(stderr, "Register allocation error: %s\n", message);
  exit(1);
}

static int validTemp(Addr temp, int temporaryCount) {
  return temp >= 0 && (uintmax_t)temp < (uintmax_t)temporaryCount;
}

static int findLabel(InstrList instructions, int count, Addr label) {
  for (int i = 0; i < count; ++i) {
    if (instructions[i]->opcode == I_LABEL && instructions[i]->arg1 == label)
      return i;
  }
  fprintf(stderr, "MIPS generation error: label L%ld was not defined\n", (long)label);
  exit(1);
}

/* Return the virtual temporaries read and written by an instruction. */
static void instructionUsesDefs(const Instr* instruction,
                                Addr uses[2], int* useCount,
                                Addr* definition, int* hasDefinition) {
  *useCount = 0;
  *hasDefinition = 0;
  *definition = 0;

  switch (instruction->opcode) {
    case I_MOVE:
      uses[(*useCount)++] = instruction->arg2;
      *definition = instruction->arg1;
      *hasDefinition = 1;
      break;
    case I_MOVEI:
      *definition = instruction->arg1;
      *hasDefinition = 1;
      break;
    case I_ADD:
    case I_SUB:
    case I_MUL:
    case I_DIV:
    case I_MOD:
      uses[(*useCount)++] = instruction->arg2;
      uses[(*useCount)++] = instruction->arg3;
      *definition = instruction->arg1;
      *hasDefinition = 1;
      break;
    case I_WRITE:                       /* WRITE arg1: le arg1 */
      uses[(*useCount)++] = instruction->arg1;
      break;
    case I_READ:                        /* READ arg1: define arg1 */
      *definition = instruction->arg1;
      *hasDefinition = 1;
      break;
    case I_COND:
      uses[(*useCount)++] = instruction->arg1;
      uses[(*useCount)++] = instruction->arg3;
      break;
    case I_LABEL:
    case I_JUMP:
      break;
    default:
      allocationError("unknown intermediate instruction");
  }
}

static void addInterferenceEdge(unsigned char* graph, int count, int a, int b) {
  if (a == b) return;
  graph[(size_t)a * (size_t)count + (size_t)b] = 1;
  graph[(size_t)b * (size_t)count + (size_t)a] = 1;
}

static RegisterAllocation allocateRegisters(InstrList instructions, int count) {
  RegisterAllocation result;
  result.colour = NULL;
  result.spillSlot = NULL;
  result.spillCount = 0;
  result.temporaryCount = temp_count;

  const int nt = temp_count;
  if (nt < 0) allocationError("invalid temporary count");

  result.colour = (int*)malloc((size_t)(nt ? nt : 1) * sizeof(int));
  result.spillSlot = (int*)malloc((size_t)(nt ? nt : 1) * sizeof(int));
  if (!result.colour || !result.spillSlot)
    allocationError("out of memory allocating temporary map");

  for (int t = 0; t < nt; ++t) {
    result.colour[t] = NO_REGISTER;
    result.spillSlot[t] = NO_REGISTER;
  }
  if (nt == 0 || count == 0) return result;

  /* Build the control-flow graph: every instruction has at most two successors. */
  int* successor1 = (int*)malloc((size_t)count * sizeof(int));
  int* successor2 = (int*)malloc((size_t)count * sizeof(int));
  size_t liveCells = (size_t)count * (size_t)nt;
  unsigned char* liveIn = (unsigned char*)calloc(liveCells, sizeof(unsigned char));
  unsigned char* liveOut = (unsigned char*)calloc(liveCells, sizeof(unsigned char));
  if (!successor1 || !successor2 || !liveIn || !liveOut)
    allocationError("out of memory allocating liveness information");

  for (int i = 0; i < count; ++i) {
    successor1[i] = -1;
    successor2[i] = -1;
    Instr* instruction = instructions[i];

    if (instruction->opcode == I_JUMP) {
      successor1[i] = findLabel(instructions, count, instruction->arg1);
    } else if (instruction->opcode == I_COND) {
      successor1[i] = findLabel(instructions, count, instruction->arg4);
      successor2[i] = findLabel(instructions, count, instruction->arg5);
      if (successor1[i] == successor2[i]) successor2[i] = -1;
    } else if (i + 1 < count) {
      successor1[i] = i + 1;
    }
  }

  /*
   * Backwards fixed-point liveness analysis:
   *   in[i]  = gen[i] union (out[i] - kill[i])
   *   out[i] = union(in[j]) for j in succ[i]
   */
  int changed;
  do {
    changed = 0;
    for (int i = count - 1; i >= 0; --i) {
      Addr uses[2], definition;
      int useCount, hasDefinition;
      instructionUsesDefs(instructions[i], uses, &useCount,
                          &definition, &hasDefinition);
      if (hasDefinition && !validTemp(definition, nt))
        allocationError("instruction defines an invalid temporary");
      for (int u = 0; u < useCount; ++u) {
        if (!validTemp(uses[u], nt))
          allocationError("instruction uses an invalid temporary");
      }

      size_t row = (size_t)i * (size_t)nt;
      for (int t = 0; t < nt; ++t) {
        unsigned char newOut = 0;
        if (successor1[i] >= 0)
          newOut |= liveIn[(size_t)successor1[i] * (size_t)nt + (size_t)t];
        if (successor2[i] >= 0)
          newOut |= liveIn[(size_t)successor2[i] * (size_t)nt + (size_t)t];

        unsigned char newIn = newOut;
        if (hasDefinition && (int)definition == t) newIn = 0;
        for (int u = 0; u < useCount; ++u)
          if ((int)uses[u] == t) newIn = 1;

        if (liveOut[row + (size_t)t] != newOut) {
          liveOut[row + (size_t)t] = newOut;
          changed = 1;
        }
        if (liveIn[row + (size_t)t] != newIn) {
          liveIn[row + (size_t)t] = newIn;
          changed = 1;
        }
      }
    }
  } while (changed);

  /*
   * Build the interference graph.  A definition interferes with every value
   * live afterwards, except the source of x := y (the standard move exception).
   * Also connect operands read by the same instruction: both must be available
   * in distinct registers at the same time, even if they die at that instruction.
   */
  size_t graphCells = (size_t)nt * (size_t)nt;
  unsigned char* graph = (unsigned char*)calloc(graphCells, sizeof(unsigned char));
  if (!graph) allocationError("out of memory allocating interference graph");

  for (int i = 0; i < count; ++i) {
    Addr uses[2], definition;
    int useCount, hasDefinition;
    instructionUsesDefs(instructions[i], uses, &useCount,
                        &definition, &hasDefinition);

    if (useCount == 2) {
      addInterferenceEdge(graph, nt, (int)uses[0], (int)uses[1]);
    }

    if (hasDefinition) {
      int defined = (int)definition;
      size_t row = (size_t)i * (size_t)nt;
      for (int other = 0; other < nt; ++other) {
        if (!liveOut[row + (size_t)other]) continue;
        if (instructions[i]->opcode == I_MOVE && other == (int)uses[0])
          continue;
        addInterferenceEdge(graph, nt, defined, other);
      }
    }
  }

  /*
   * Simplification: repeatedly remove a node with degree < K.  If none exists,
   * remove a highest-degree node as a potential spill.  Selection then colours
   * nodes in reverse order, spilling only when no colour is available.
   */
  unsigned char* removed = (unsigned char*)calloc((size_t)nt, sizeof(unsigned char));
  int* stack = (int*)malloc((size_t)nt * sizeof(int));
  if (!removed || !stack) allocationError("out of memory simplifying interference graph");

  int stackSize = 0;
  while (stackSize < nt) {
    int candidate = -1;
    int highestDegree = -1;

    for (int t = 0; t < nt; ++t) {
      if (removed[t]) continue;
      int degree = 0;
      for (int other = 0; other < nt; ++other)
        if (!removed[other] && graph[(size_t)t * (size_t)nt + (size_t)other])
          ++degree;
      if (degree < NREGS) {
        candidate = t;
        break;
      }
      if (degree > highestDegree) {
        highestDegree = degree;
        candidate = t;
      }
    }

    if (candidate < 0) allocationError("could not simplify interference graph");
    removed[candidate] = 1;
    stack[stackSize++] = candidate;
  }

  while (stackSize > 0) {
    int t = stack[--stackSize];
    unsigned char usedColours[NREGS] = { 0 };

    for (int other = 0; other < nt; ++other) {
      if (graph[(size_t)t * (size_t)nt + (size_t)other] &&
          result.colour[other] != NO_REGISTER) {
        usedColours[result.colour[other]] = 1;
      }
    }

    int colour;
    for (colour = 0; colour < NREGS; ++colour)
      if (!usedColours[colour]) break;

    if (colour < NREGS) {
      result.colour[t] = colour;
    } else {
      result.spillSlot[t] = result.spillCount++;
    }
  }

  free(successor1);
  free(successor2);
  free(liveIn);
  free(liveOut);
  free(graph);
  free(removed);
  free(stack);
  return result;
}

static int stackOffset(const RegisterAllocation* allocation, Addr temp) {
  if (!validTemp(temp, allocation->temporaryCount) ||
      allocation->spillSlot[(int)temp] == NO_REGISTER)
    allocationError("requested stack slot for a non-spilled temporary");
  return allocation->spillSlot[(int)temp] * 4;
}

/* Resolve a virtual temporary to a physical register, loading it if spilled. */
static const char* readRegister(FILE* out, const RegisterAllocation* allocation,
                               Addr temp, int scratchIndex) {
  if (!validTemp(temp, allocation->temporaryCount))
    allocationError("invalid temporary while emitting MIPS");

  int id = (int)temp;
  if (allocation->colour[id] != NO_REGISTER)
    return mipsRegisters[allocation->colour[id]];

  if (scratchIndex < 0 || scratchIndex >= NSCRATCH)
    allocationError("not enough scratch registers for spilled operands");

  fprintf(out, "\tlw %s, %d($sp)\n", scratchRegisters[scratchIndex],
          stackOffset(allocation, temp));
  return scratchRegisters[scratchIndex];
}

/* Resolve a destination, using a scratch register when it must be spilled. */
static const char* writeRegister(const RegisterAllocation* allocation,
                                Addr temp, int scratchIndex) {
  if (!validTemp(temp, allocation->temporaryCount))
    allocationError("invalid destination temporary while emitting MIPS");

  int id = (int)temp;
  if (allocation->colour[id] != NO_REGISTER)
    return mipsRegisters[allocation->colour[id]];

  if (scratchIndex < 0 || scratchIndex >= NSCRATCH)
    allocationError("not enough scratch registers for spilled destination");
  return scratchRegisters[scratchIndex];
}

static void storeSpilledDestination(FILE* out,
                                    const RegisterAllocation* allocation,
                                    Addr temp, const char* sourceRegister) {
  int id = (int)temp;
  if (allocation->colour[id] == NO_REGISTER)
    fprintf(out, "\tsw %s, %d($sp)\n", sourceRegister,
            stackOffset(allocation, temp));
}

// Instrução MIPS de uma operação aritmética.
static const char* mipsOp(Opcode op) {
  switch (op) {
    case I_ADD: return "add";
    case I_SUB: return "sub";
    case I_MUL: return "mul";
    case I_DIV: return "div";
    case I_MOD: return "rem";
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
  RegisterAllocation allocation = allocateRegisters(l, n);
  int frameSize = allocation.spillCount * 4;
  if (frameSize % 8 != 0) frameSize += 4; /* keep the stack 8-byte aligned */

  fprintf(out, "\t.text\n\t.globl main\nmain:\n");
  if (frameSize > 0)
    fprintf(out, "\taddiu $sp, $sp, -%d\n", frameSize);

  for (int k = 0; k < n; k++) {
    Instr* i = l[k];
    switch (i->opcode) {
      case I_MOVE: {
        const char* src = readRegister(out, &allocation, i->arg2, 1);
        const char* dest = writeRegister(&allocation, i->arg1, 0);
        fprintf(out, "\tmove %s, %s\n", dest, src);
        storeSpilledDestination(out, &allocation, i->arg1, dest);
        break;
      }
      case I_MOVEI: {
        const char* dest = writeRegister(&allocation, i->arg1, 0);
        fprintf(out, "\tli %s, %ld\n", dest, (long)i->arg2);
        storeSpilledDestination(out, &allocation, i->arg1, dest);
        break;
      }
      case I_ADD:
      case I_SUB:
      case I_MUL:
      case I_DIV:
      case I_MOD: {
        const char* dest = writeRegister(&allocation, i->arg1, 0);
        const char* a = readRegister(out, &allocation, i->arg2, 1);
        const char* b = readRegister(out, &allocation, i->arg3, 2);
        fprintf(out, "\t%s %s, %s, %s\n", mipsOp(i->opcode), dest, a, b);
        storeSpilledDestination(out, &allocation, i->arg1, dest);
        break;
      }
      case I_LABEL:
        fprintf(out, "L%ld:\n", (long)i->arg1);
        break;
      case I_JUMP:
        fprintf(out, "\tj L%ld\n", (long)i->arg1);
        break;
      case I_COND: {
        const char* a = readRegister(out, &allocation, i->arg1, 1);
        const char* b = readRegister(out, &allocation, i->arg3, 2);
        /* If one target is the next label, only the other branch is needed. */
        Instr* next = (k + 1 < n) ? l[k + 1] : NULL;
        int nextIsLabel = next != NULL && next->opcode == I_LABEL;
        Relop rel = (Relop)i->arg2;
        if (nextIsLabel && next->arg1 == i->arg5) {
          fprintf(out, "\t%s %s, %s, L%ld\n", branchOp(rel), a, b,
                  (long)i->arg4);
        } else if (nextIsLabel && next->arg1 == i->arg4) {
          fprintf(out, "\t%s %s, %s, L%ld\n", branchOp(negateRel(rel)), a, b,
                  (long)i->arg5);
        } else {
          fprintf(out, "\t%s %s, %s, L%ld\n", branchOp(rel), a, b,
                  (long)i->arg4);
          fprintf(out, "\tj L%ld\n", (long)i->arg5);
        }
        break;
		   }
     case I_WRITE: {
    const char* src = readRegister(out, &allocation, i->arg1, 1);
    fprintf(out, "\tmove $a0, %s\n\tli $v0, 1\n\tsyscall\n", src);
    fprintf(out, "\tli $a0, 10\n\tli $v0, 11\n\tsyscall\n");
    break;
}

case I_READ: {
    const char* dest = writeRegister(&allocation, i->arg1, 0);
    fprintf(out, "\tli $v0, 5\n\tsyscall\n\tmove %s, $v0\n", dest);
    storeSpilledDestination(out, &allocation, i->arg1, dest);
    break;
}
    }
  }

  fprintf(out, "\tli $v0, 10\n\tsyscall\n");

  free(allocation.colour);
  free(allocation.spillSlot);
}
