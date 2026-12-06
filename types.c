#include "types.h"

const char *type_name(Type type) {
  switch (type) {
    case TYPE_UNCHECKED: return "unchecked";
    case TYPE_ERROR:     return "error";
    case TYPE_INTEGER:   return "integer";
    case TYPE_REAL:      return "real";
    case TYPE_BOOLEAN:   return "boolean";
    default:             return "unknown";
  }
}

int type_is_numeric(Type type) {
  return type == TYPE_INTEGER || type == TYPE_REAL;
}

Type type_promote_numeric(Type left, Type right) {
  if (!type_is_numeric(left) || !type_is_numeric(right))
    return TYPE_ERROR;
  if (left == TYPE_REAL || right == TYPE_REAL)
    return TYPE_REAL;

  return TYPE_INTEGER;
}
