// Compilador: AST de expressões -> código intermédio de três endereços
#ifndef COMPILE_H
#define COMPILE_H
#include "ast.h"
#include "code.h"
#include "semantic.h"

// Indica o resultado da analise semantica (tipos das expressoes e das variaveis, conversoes
// int -> real). Tem de ser chamada antes de compilar.
void compileSetSemantic(const SemanticResult* sem);

// Gera em code[] as instruções que calculam e.
// Devolve o número do temporário onde fica o valor da expressão.
Addr compileExp(Expr* e);

// Compila uma expressao booleana: a execucao salta para labelTrue se e for
// verdadeira e para labelFalse se for falsa (nao ha valor num temporario).
void compileBool(BoolExpr* e, Addr labelTrue, Addr labelFalse);
void compileCmd(Cmd* c);

#endif
