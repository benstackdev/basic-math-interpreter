#pragma once

#include "lexer.h"
#include <stdbool.h>

#define MAX_STACK_SIZE 50
#define STACK_START -1
#define STACK_END MAX_STACK_SIZE - 1

typedef struct TokStack {
  Token arr[MAX_STACK_SIZE];
  int top;
} TokStack;

bool tok_stack_is_empty(TokStack *stack);
bool tok_stack_is_full(TokStack *stack);

void tok_stack_push(TokStack *stack, Token t);
Token tok_stack_pop(TokStack *stack);
Token tok_stack_peek(TokStack *stack);
