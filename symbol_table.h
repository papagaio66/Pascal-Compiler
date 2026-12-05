#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stddef.h>
#include "types.h"

/*
 * A SymbolId is the stable identity of a declaration during one compilation.
 * IDs are independent of source variable names and can later be used by the
 * IR generator and backends.
 */
typedef unsigned int SymbolId;

#define SYMBOL_ID_INVALID ((SymbolId)0)

typedef struct Symbol {
    SymbolId id;
    char *name;
    Type type;
    struct Symbol *next;
} Symbol;

typedef struct SymbolTable {
    Symbol *head;
    SymbolId next_id;
    size_t count;
} SymbolTable;

void symbol_table_init(SymbolTable *table);

/*
 * Inserts a declaration.
 *
 * Returns:
 *   pointer to the inserted Symbol on success;
 *   NULL if the name is already declared or allocation fails.
 *
 * The table takes its own copy of name.
 */
Symbol *symbol_table_insert(
    SymbolTable *table,
    const char *name,
    Type type
);

/* Looks up the currently declared symbol by source name. */
Symbol *symbol_table_lookup(
    const SymbolTable *table,
    const char *name
);

/* Looks up a symbol by its stable ID. */
Symbol *symbol_table_lookup_id(
    const SymbolTable *table,
    SymbolId id
);

void symbol_table_destroy(SymbolTable *table);

#endif
