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
    case DIVI:  return I_DIV;     // div: divisao inteira
    case MOD:   return I_MOD;     // mod: resto da divisao inteira
    case DIV:   fail("real division '/' needs real numbers (not supported yet)");
                break;
    default:    fail("operator not supported by the intermediate code");
  }
  return I_ADD;   // nunca chega aqui (fail termina o programa)
}

// Cada variavel do programa fica num temporario fixo (criado no primeiro uso).
#define MAX_VARS 100
static char* varNames[MAX_VARS];
static Addr varTemps[MAX_VARS];
static int nVars = 0;

static Addr varTemp(const char* name) {
  for (int i = 0; i < nVars; i++)
    if (strcmp(varNames[i], name) == 0) return varTemps[i];
  if (nVars >= MAX_VARS) fail("too many variables");
  varNames[nVars] = strdup(name);
  varTemps[nVars] = newTemp();
  return varTemps[nVars++];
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

    case E_VARIABLE:
      emit(mkMove(dest, varTemp(e->attr.variable)));    // dest := temporario da variavel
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

// Operador de comparacao da AST -> Relop.
static Relop relopOf(int op) {
  switch (op) {
    case EQ:  return R_EQ;
    case NEQ: return R_NEQ;
    case LT:  return R_LT;
    case GT:  return R_GT;
    case LE:  return R_LE;
    case GE:  return R_GE;
    default:  fail("unknown comparison operator");
  }
  return R_EQ;   // nunca chega aqui (fail termina o programa)
}

void compileBool(BoolExpr* e, Addr lt, Addr lf) {
  if (e == 0)
    fail("null boolean expression");

  switch (e->kind) {
    case BE_BOOLEAN:                                    // true / false
      emit(mkJump(e->attr.value ? lt : lf));
      break;

    case BE_COMPARE: {                                  // e1 relop e2
      Addr t1 = newTemp();
      Addr t2 = newTemp();
      transExp(e->attr.comp.left, t1);
      transExp(e->attr.comp.right, t2);
      emit(mkCond(t1, relopOf(e->attr.comp.operator), t2, lt, lf));
      break;
    }

    case BE_GATES: {
      Addr mid = newLabel();
      switch (e->attr.gate.operator) {
        case AND:                                       // se b1 e falsa, a conjuncao e falsa
          compileBool(e->attr.gate.left, mid, lf);
          emit(mkLabel(mid));
          compileBool(e->attr.gate.right, lt, lf);
          break;
        case OR:                                        // se b1 e verdadeira, a disjuncao e verdadeira
          compileBool(e->attr.gate.left, lt, mid);
          emit(mkLabel(mid));
          compileBool(e->attr.gate.right, lt, lf);
          break;
        case XOR: {                                     // verdadeira se b1 e b2 diferem
          Addr other = newLabel();
          compileBool(e->attr.gate.left, mid, other);   // b1 verdadeira -> b2 tem de ser falsa
          emit(mkLabel(mid));
          compileBool(e->attr.gate.right, lf, lt);
          emit(mkLabel(other));                         // b1 falsa -> b2 tem de ser verdadeira
          compileBool(e->attr.gate.right, lt, lf);
          break;
        }
        default:
          fail("unknown boolean operator");
      }
      break;
    }

    case BE_INNER:                                      // not b: trocar as etiquetas
      compileBool(e->attr.inner, lf, lt);
      break;

    case BE_VARIABLE: {                                 // variavel booleana: 0 = falsa, !=0 = verdadeira
      Addr zero = newTemp();
      emit(mkMoveI(zero, 0));
      emit(mkCond(varTemp(e->attr.variable), R_NEQ, zero, lt, lf));
      break;
    }
  }
}

Addr compileExp(Expr* e) {
  Addr dest = newTemp();
  transExp(e, dest);
  return dest;
}

// Gera o codigo do comando c. Os comandos nao devolvem valor: so acrescentam
// instrucoes com emit. Cada if/while cria as etiquetas de que precisa (newLabel).
void compileCmd(Cmd* c) {
  if (c == 0)
    fail("null command");

  switch (c->kind) {
    case C_DECL:                                        // declaracao: nao gera codigo
      break;

    case C_ASSIGN:                                      // var := expr
      transExp(c->attr.assign.value, varTemp(c->attr.assign.var));
      break;

    case C_BOOLASSIGN: {                                // var := bexpr   (guarda 1 ou 0)
      Addr lt = newLabel();
      Addr lf = newLabel();
      Addr lend = newLabel();
      Addr v = varTemp(c->attr.boolassign.var);
      compileBool(c->attr.boolassign.value, lt, lf);
      emit(mkLabel(lt));
      emit(mkMoveI(v, 1));
      emit(mkJump(lend));
      emit(mkLabel(lf));
      emit(mkMoveI(v, 0));
      emit(mkLabel(lend));
      break;
    }

    case C_COMMANDS:                                    // c1 ; c2
      compileCmd(c->attr.commands.left);
      compileCmd(c->attr.commands.right);
      break;

    case C_IFTHEN: {                                    // if b then c
      Addr lt = newLabel();
      Addr lend = newLabel();
      compileBool(c->attr.ifthen.cond, lt, lend);
      emit(mkLabel(lt));
      compileCmd(c->attr.ifthen.thenCmd);
      emit(mkLabel(lend));
      break;
    }

    case C_IFELSE: {                                    // if b then c1 else c2
      Addr lt = newLabel();
      Addr lf = newLabel();
      Addr lend = newLabel();
      compileBool(c->attr.ifelse.cond, lt, lf);
      emit(mkLabel(lt));
      compileCmd(c->attr.ifelse.thenCmd);
      emit(mkJump(lend));
      emit(mkLabel(lf));
      compileCmd(c->attr.ifelse.elseCmd);
      emit(mkLabel(lend));
      break;
    }

    case C_WHILE: {                                     // while b do c
      Addr ltest = newLabel();
      Addr lbody = newLabel();
      Addr lend = newLabel();
      emit(mkLabel(ltest));
      compileBool(c->attr.loop.cond, lbody, lend);
      emit(mkLabel(lbody));
      compileCmd(c->attr.loop.thenCmd);
      emit(mkJump(ltest));
      emit(mkLabel(lend));
      break;
    }

    case C_WRITE:                                       // write(expr)
      emit(mkWrite(compileExp(c->attr.write.value)));
      break;

    case C_READ:                                        // read(var)
      emit(mkRead(varTemp(c->attr.read.var)));
      break;
  }
}