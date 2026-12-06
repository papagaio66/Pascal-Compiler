// Compilador: AST de expressões -> código intermédio de três endereços
#ifndef COMPILE_H
#define COMPILE_H
#include "ast.h"
#include "code.h"

// Gera em code[] as instruções que calculam e.
// Devolve o número do temporário onde fica o valor da expressão.
Addr compileExp(Expr* e);

#endif
