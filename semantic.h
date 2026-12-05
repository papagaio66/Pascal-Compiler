#ifndef SEMANTIC_H
#define SEMANTIC_H

#include <stddef.h>
#include "ast.h"
#include "types.h"
#include "symbol_table.h"

/*
 * The semantic analyser intentionally handles only:
 *
 *   - integer and real declarations (C_DECL);
 *   - assignments with arithmetic expressions (C_ASSIGN);
 *   - command sequences (C_COMMANDS);
 *   - integer/real literals, variables, unary +/-, and arithmetic
 *     binary expressions.
 *
 * Boolean expressions, READ, WRITE, IF, WHILE and other command forms are
 * outside this first expression-only version.
 *
 * The AST in the repository is not modified. Instead, semantic annotations
 * are kept in side tables indexed by AST node address. This allows this
 * implementation to work with the current ast.h while still making inferred
 * types, symbol identities and required conversions available to later
 * compiler phases.
 */

typedef struct SemanticExprInfo SemanticExprInfo;
typedef struct SemanticAssignmentInfo SemanticAssignmentInfo;

typedef struct SemanticResult {
    int success;
    size_t error_count;

    /*
     * Keep this table alive while later phases need symbol names/types/IDs.
     */
    SymbolTable symbols;

    /* Private linked lists; access them through the query functions below. */
    SemanticExprInfo *expression_info;
    SemanticAssignmentInfo *assignment_info;
} SemanticResult;

/*
 * Analyses the command tree.
 *
 * The root is normally the Cmd* produced by the parser. Declarations must
 * occur before their uses, matching the current grammar's declaration block.
 *
 * Returns an allocated result. The caller must call
 * semantic_result_destroy() when finished with it.
 */
SemanticResult *semantic_analyze(Cmd *root);

/* Frees the semantic result, annotations and symbol table. */
void semantic_result_destroy(SemanticResult *result);

/* Returns the inferred type of an expression, or TYPE_UNCHECKED if absent. */
Type semantic_expr_type(
    const SemanticResult *result,
    const Expr *expr
);

/*
 * Returns the symbol ID referenced by an E_VARIABLE expression.
 * Returns SYMBOL_ID_INVALID for non-variable expressions or unresolved names.
 */
SymbolId semantic_expr_symbol(
    const SemanticResult *result,
    const Expr *expr
);

/*
 * Returns the type to which this expression must be converted by its parent.
 *
 * TYPE_UNCHECKED means no semantic annotation exists.
 * TYPE_ERROR means no conversion is required.
 * TYPE_INTEGER or TYPE_REAL means the backend/IR generator must convert the
 * expression's value to that target type at this use site.
 *
 * Example: for integer + real, the integer operand has cast type REAL.
 */
Type semantic_expr_cast_type(
    const SemanticResult *result,
    const Expr *expr
);

/* Returns the resolved target symbol ID for a C_ASSIGN command. */
SymbolId semantic_assignment_symbol(
    const SemanticResult *result,
    const Cmd *assignment
);

#endif
