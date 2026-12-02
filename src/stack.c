#include "stack.h"
#include "error.h"

bool tok_stack_is_empty(TokStack *stack) {
  return (stack->top <= STACK_START);
}

bool tok_stack_is_full(TokStack *stack) {
  return (stack->top >= STACK_END);
}

void tok_stack_push(TokStack *stack, Token t) {
  if (tok_stack_is_full(stack)) {
    show_error(PARSE, "Stack full, cannot push");
    return;
  }

  stack->arr[++stack->top] = t;
}

Token tok_stack_pop(TokStack *stack) {
  if (tok_stack_is_empty(stack)) {
    show_error(PARSE, "Stack empty, cannot pop");
    return (Token) {END, 0};
  }

  return stack->arr[stack->top--];
}

Token tok_stack_peek(TokStack *stack) {
  if (tok_stack_is_empty(stack)) {
    show_error(PARSE, "Stack empty, cannot pop");
    return (Token) {END, 0};
  }

  return stack->arr[stack->top];
}
