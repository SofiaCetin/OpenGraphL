#ifndef _SCRIPT_H
#  define _SCRIPT_H

#include "tree.h"

List expr_lexer(char* expr);
Node* parse_expr(List* l);
double get_point(Node* ast, double x, int* skip);
void free_parsed_expr(Node* ast, List* l);

#endif
