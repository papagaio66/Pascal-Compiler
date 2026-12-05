#include "symbol_table.h"

#include <stdlib.h>
#include <string.h>

static char *copy_string(const char *source)
{
    size_t length;
    char *copy;

    if (source == NULL)
        return NULL;

    length = strlen(source) + 1;
    copy = (char *)malloc(length);

    if (copy == NULL)
        return NULL;

    memcpy(copy, source, length);
    return copy;
}

void symbol_table_init(SymbolTable *table)
{
    if (table == NULL)
        return;

    table->head = NULL;
    table->next_id = 1; /* 0 is reserved as SYMBOL_ID_INVALID */
    table->count = 0;
}

Symbol *symbol_table_lookup(
    const SymbolTable *table,
    const char *name
)
{
    Symbol *current;

    if (table == NULL || name == NULL)
        return NULL;

    current = table->head;

    while (current != NULL) {
        if (strcmp(current->name, name) == 0)
            return current;

        current = current->next;
    }

    return NULL;
}

Symbol *symbol_table_lookup_id(
    const SymbolTable *table,
    SymbolId id
)
{
    Symbol *current;

    if (table == NULL || id == SYMBOL_ID_INVALID)
        return NULL;

    current = table->head;

    while (current != NULL) {
        if (current->id == id)
            return current;

        current = current->next;
    }

    return NULL;
}

Symbol *symbol_table_insert(
    SymbolTable *table,
    const char *name,
    Type type
)
{
    Symbol *symbol;

    if (table == NULL || name == NULL || !type_is_numeric(type))
        return NULL;

    if (symbol_table_lookup(table, name) != NULL)
        return NULL;

    if (table->next_id == SYMBOL_ID_INVALID)
        return NULL; /* ID counter wrapped around */

    symbol = (Symbol *)malloc(sizeof(Symbol));
    if (symbol == NULL)
        return NULL;

    symbol->name = copy_string(name);
    if (symbol->name == NULL) {
        free(symbol);
        return NULL;
    }

    symbol->id = table->next_id++;
    symbol->type = type;

    /* Insert at the head. Lookup remains straightforward. */
    symbol->next = table->head;
    table->head = symbol;
    table->count++;

    return symbol;
}

void symbol_table_destroy(SymbolTable *table)
{
    Symbol *current;

    if (table == NULL)
        return;

    current = table->head;

    while (current != NULL) {
        Symbol *next = current->next;
        free(current->name);
        free(current);
        current = next;
    }

    table->head = NULL;
    table->next_id = 1;
    table->count = 0;
}
