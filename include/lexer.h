#pragma once

#include "error.h"

typedef enum TOKEN_TYPE { END, NUM, ADD, SUB, MUL, DIV, UMI, LBR, RBR } TOKEN_TYPE;

typedef struct Token Token;

struct Token {
  enum TOKEN_TYPE type;
  long double value;  
};

ERROR_TYPE tokenize(char* in, Token* tokens);
void print_tokens(Token* tokens);
