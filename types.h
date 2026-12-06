#ifndef TYPES_H
#define TYPES_H

/*
 * Types understood by the expression-only semantic analyser.
 *
 * TYPE_ERROR is an error sentinel. It is not a valid source-language type.
 * TYPE_UNCHECKED is useful when inspecting semantic information before an
 * expression has been analysed.
 */
typedef enum Type {
    TYPE_UNCHECKED = 0,
    TYPE_ERROR,
    TYPE_INTEGER,
    TYPE_REAL,
    TYPE_BOOLEAN
} Type;

const char *type_name(Type type);

/*
 * Returns true for INTEGER and REAL.
 */
int type_is_numeric(Type type);

/*
 * Returns the common numeric type for an arithmetic operation:
 *   INTEGER + INTEGER -> INTEGER
 *   INTEGER + REAL    -> REAL
 *   REAL + INTEGER    -> REAL
 *   REAL + REAL       -> REAL
 *
 * Returns TYPE_ERROR if either input is not numeric.
 */
Type type_promote_numeric(Type left, Type right);

#endif
