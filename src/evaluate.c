#include <stdlib.h>

#include "evaluate.h"
#include "lexer.h"
#include "stack.h"
#include "error.h"

ERROR_TYPE bin_exp(long double n1, long double n2, TOKEN_TYPE op, long double *ans) {
  switch(op) {
    case ADD:
      *ans = n1 + n2;
      break;
    case SUB:
      *ans = n1 - n2;
      break;  
    case MUL:
      *ans = n1 * n2;
      break;
    case DIV:
      // check for div by 0
      if (n2 == 0) {
        show_error(EVAL_ERROR, "Cannot divide by zero");
        return EVAL_ERROR;
      }
      *ans = n1 / n2;
      break;  
    default:
      show_error(EVAL_ERROR, "Unrecognized operator");
      return EVAL_ERROR;
  }
  
  return NO_ERROR;
}

ERROR_TYPE evaluate_tokens(Token *tokens, long double *res) {
  TokStack stack = { .top = -1 };  

  while (tokens->type != END) {
    if (tokens->type == NUM) {
      tok_stack_push(&stack, (Token){NUM, tokens++->value});
      continue;
    } else if (tokens->type == UMI) {
      long double n = tok_stack_pop(&stack).value;
      tok_stack_push(&stack, (Token){NUM, -n});
      tokens++;
      continue;
    }

    long double n2 = tok_stack_pop(&stack).value;
    long double n1 = tok_stack_pop(&stack).value;
    long double ans;

    if (bin_exp(n1, n2, tokens++->type, &ans) != NO_ERROR) {
      return EVAL_ERROR;
    }

    tok_stack_push(&stack, (Token){NUM, ans});
  }

  *res = tok_stack_pop(&stack).value;

  return NO_ERROR;
}
