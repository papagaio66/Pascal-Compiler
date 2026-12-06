#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.h"   // tokens PLUS, MINUS, TIMES, DIV, ...
#include "code.h"
#include "compileAbsTree.h"

static void fail(const char* msg) {
  fprintf(stderr, "Compile error: %s\n", msg);
  exit(1);
}

// Informacao semantica (tipos das expressoes e das variaveis), indicada pelo main.
static const SemanticResult* sem = NULL;

void compileSetSemantic(const SemanticResult* s) {
  sem = s;
}

// Tipo (TYPE_INTEGER ou TYPE_REAL) que a analise semantica calculou para e.
static Type typeOfExpr(Expr* e) {
  Type t = semantic_expr_type(sem, e);
  if (t != TYPE_INTEGER && t != TYPE_REAL)
    fail("expression without semantic type information");
  return t;
}

// Tipo que o valor de e deve ter quando o pai o usa: real se a analise semantica pediu
// uma conversao para real, senao o proprio tipo de e.
static Type wantedType(Expr* e) {
  return semantic_expr_cast_type(sem, e) == TYPE_REAL ? TYPE_REAL : typeOfExpr(e);
}

// Novo temporario do tipo pedido (inteiro ou real).
static Addr newTempOf(Type t) {
  return t == TYPE_REAL ? newTempReal() : newTemp();
}

// Operador da AST -> opcode aritmético.
static Opcode binOpcode(int op, int isReal) {
  switch (op) {
    case PLUS:  return isReal ? I_FADD : I_ADD;
    case MINUS: return isReal ? I_FSUB : I_SUB;
    case TIMES: return isReal ? I_FMUL : I_MUL;
    case DIV:                                           // "/": divisao real
      if (!isReal) fail("real division '/' with an integer result");
      return I_FDIV;
    case DIVI:                                          // div: divisao inteira
      if (isReal) fail("div needs integer operands");
      return I_DIV;
    case MOD:                                           // mod: resto da divisao inteira
      if (isReal) fail("mod needs integer operands");
      return I_MOD;
    default:    fail("operator not supported by the intermediate code");
  }
  return I_ADD;   // nunca chega aqui (fail termina o programa)
}

// Cada variavel do programa fica num temporario fixo (criado no primeiro uso).
// inteiro ou real conforme o tipo declarado (boolean usa um temporario inteiro).
#define MAX_VARS 100
static char* varNames[MAX_VARS];
static Addr varTemps[MAX_VARS];
static int nVars = 0;

static Addr varTemp(const char* name) {
  for (int i = 0; i < nVars; i++)
    if (strcmp(varNames[i], name) == 0) return varTemps[i];
  if (nVars >= MAX_VARS) fail("too many variables");
  const Symbol* sym = sem ? symbol_table_lookup(&sem->symbols, name) : NULL;
  if (sym == NULL) fail("variable without semantic information");
  varNames[nVars] = strdup(name);
  varTemps[nVars] = newTempOf(sym->type == TYPE_REAL ? TYPE_REAL : TYPE_INTEGER);
  return varTemps[nVars++];
}

static void transExp(Expr* e, Addr dest);

// Gera o codigo de e num temporario novo, ja do tipo que o pai precisa: se a analise
// semantica pediu uma conversao int -> real, acrescenta I2F e devolve o temporario real.
static Addr operand(Expr* e) {
  Type own = typeOfExpr(e);
  Addr v = newTempOf(own);
  transExp(e, v);
  if (own == TYPE_INTEGER && wantedType(e) == TYPE_REAL) {
    Addr r = newTempReal();
    emit(mkI2F(r, v));
    return r;
  }
  return v;
}

// Gera o código de e de modo a que o valor fique no temporário dest.
// dest tem de ser do tipo proprio de e (inteiro ou real); conversoes: ver operand().
// dest é um atributo herdado; as instruções são acrescentadas com emit.
static void transExp(Expr* e, Addr dest) {
  if (e == 0)
    fail("null expression");

  switch (e->kind) {
    case E_INTEGER:
      emit(mkMoveI(dest, e->attr.value));
      break;

    case E_REAL:
      emit(mkMoveF(dest, e->attr.real));
      break;

    case E_VARIABLE:
      emit(mkMove(dest, varTemp(e->attr.variable)));    // dest := temporario da variavel
      break;

    case E_UNARY:
      if (e->attr.unary.operator == PLUS) {
        transExp(e->attr.unary.operand, dest);          // +e  ==  e
      } else if (e->attr.unary.operator == MINUS) {     // -e  ==  0 - e  (0.0 - e se real)
        int isReal = typeOfExpr(e) == TYPE_REAL;
        Addr t1 = newTempOf(isReal ? TYPE_REAL : TYPE_INTEGER);
        Addr t2 = newTempOf(isReal ? TYPE_REAL : TYPE_INTEGER);
        emit(isReal ? mkMoveF(t1, 0.0) : mkMoveI(t1, 0));
        transExp(e->attr.unary.operand, t2);
        emit(mkOp(isReal ? I_FSUB : I_SUB, dest, t1, t2));
      } else {
        fail("unknown unary operator");
      }
      break;

    case E_OPERATION: {
      Opcode opc = binOpcode(e->attr.op.operator, typeOfExpr(e) == TYPE_REAL);
      Addr t1 = operand(e->attr.op.left);     // ja convertido para real se preciso
      Addr t2 = operand(e->attr.op.right);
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
      Addr t1 = operand(e->attr.comp.left);   // int vs real: o lado inteiro e convertido
      Addr t2 = operand(e->attr.comp.right);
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
  Addr dest = newTempOf(typeOfExpr(e));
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

    case C_ASSIGN: {                                    // var := expr
      Addr v = varTemp(c->attr.assign.var);
      Expr* val = c->attr.assign.value;
      if (wantedType(val) == typeOfExpr(val))
        transExp(val, v);                               // mesmo tipo: calcula direto na variavel
      else
        emit(mkMove(v, operand(val)));                  // real := inteiro: I2F e depois move
      break;
    }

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