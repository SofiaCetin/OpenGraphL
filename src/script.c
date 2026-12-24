#include "lexer.h"
#include "parser.h"
#include "solver.h"
#include "mystr.h"
#include <stdlib.h>

List expr_lexer(char* expr){
    char* input = strip(expr);
    List l = pre_tokenization(input);
    free(input);
    tokenization(l);
    return l;
}

Node* parse_expr(List* l){
    classify_tokens(*l);
    Node* ast = parse(*l, 1); // Mode 1 for mode EXPR
    Node* new = start_simplify_constants(ast, *l, 1);

    return new;
}

double get_point(Node* ast, double x, int* skip){
    return evaluate(ast, x, skip);
}

void free_parsed_expr(Node* ast, List* l){
    free_ast(ast);
    delete_list(l);
}
