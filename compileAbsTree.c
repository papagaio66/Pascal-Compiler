#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "parser.h"   // tokens PLUS, MINUS, TIMES, DIV, ...
#include "code.h"
#include "compileAbsTree.h"

static void fail(const char* msg) {
  fprintf(stderr, "Compile error: %s\n", msg);
  exit(1);
}

// Operador da AST -> opcode aritmético.
static Opcode binOpcode(int op) {
  switch (op) {
    case PLUS:  return I_ADD;
    case MINUS: return I_SUB;
    case TIMES: return I_MUL;
    case DIV:   return I_DIV;
    default:    fail("operator not supported by the intermediate code");
  }
  return I_ADD;   // nunca chega aqui (fail termina o programa)
}

// Gera o código de e de modo a que o valor fique no temporário dest.
// dest é um atributo herdado; as instruções são acrescentadas com emit.
static void transExp(Expr* e, Addr dest) {
  if (e == 0)
    fail("null expression");

  switch (e->kind) {
    case E_INTEGER:
      emit(mkMoveI(dest, e->attr.value));
      break;

    case E_REAL:
      fail("real numbers not supported by the intermediate code");
      break;

    case E_UNARY:
      if (e->attr.unary.operator == PLUS) {
        transExp(e->attr.unary.operand, dest);          // +e  ==  e
      } else if (e->attr.unary.operator == MINUS) {     // -e  ==  0 - e
        Addr t1 = newTemp();
        Addr t2 = newTemp();
        emit(mkMoveI(t1, 0));
        transExp(e->attr.unary.operand, t2);
        emit(mkOp(I_SUB, dest, t1, t2));
      } else {
        fail("unknown unary operator");
      }
      break;

    case E_OPERATION: {
      Opcode opc = binOpcode(e->attr.op.operator);
      Addr t1 = newTemp();
      Addr t2 = newTemp();
      transExp(e->attr.op.left, t1);
      transExp(e->attr.op.right, t2);
      emit(mkOp(opc, dest, t1, t2));
      break;
    }
  }
}

Addr compileExp(Expr* e) {
  Addr dest = newTemp();
  transExp(e, dest);
  return dest;
}