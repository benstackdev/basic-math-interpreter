#include <stdlib.h>

#include "lexer.h"
#include "stack.h"
#include "error.h"
#include "defs.h"

void parse_tokens(Token *infix, Token *postfix) {
  Token *current = infix;
  TokStack ops = { .top = -1 };

  while (current->type != END) {
    if (current->type == NUM) {
      // number
      *postfix++ = *current;
    } else if (current->type != LBR && current->type != RBR) {
      // operator
      Token top = tok_stack_peek(&ops);

      if (top.value >= current->value && top.type != LBR) {
        tok_stack_pop(&ops);
        *postfix++ = top;
      }

      tok_stack_push(&ops, *current);
    } else {
      // bracket
      if (current->type == RBR) {
        // pop off ops stack until we reach '('
        Token ops_top;
        do {
          ops_top = tok_stack_pop(&ops);

          if (ops_top.type == LBR)
            break;

          *postfix++ = ops_top;
        } while (ops.top > STACK_START);
      } else {
        // push left bracket to ops stack
        tok_stack_push(&ops, *current);
      }
    }

    current++;
  }

  // pop off anything remaining on operator stack
  while (ops.top > STACK_START)
    *postfix++ = tok_stack_pop(&ops);

  *postfix = (Token){ END, -1 };
}
