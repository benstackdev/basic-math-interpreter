#include <stdlib.h>
#include <stdbool.h>
#define SNOW_ENABLED
#include "../../include/snow.h"
#include "../../include/stack.h"

#define asserteq_tok(t1, t2)    \
asserteq((t1).type, (t2).type); \
asserteq((t1).value, (t2).value);

describe(tok_stack) {
  TokStack *stack = calloc(1, sizeof(TokStack));
  Token tok_num1 = (Token){NUM, 1.0};
  Token tok_add = (Token){ADD, 1.0};
  Token tok_num2 = (Token){NUM, 2.0};
  Token tok_end = (Token){END, 0};

  before_each() {
    bzero(stack, sizeof(TokStack));
    stack->top = -1;
  }
  
  it("stack push") {
    Token stack_top;

    tok_stack_push(stack, tok_num1);
    stack_top = tok_stack_peek(stack);
    asserteq_tok(stack_top, tok_num1);
    
    tok_stack_push(stack, tok_add);
    stack_top = tok_stack_peek(stack);
    asserteq_tok(stack_top, tok_add);

    tok_stack_push(stack, tok_num2);
    stack_top = tok_stack_peek(stack);
    asserteq_tok(stack_top, tok_num2);
  }

  it("stack pop") {
    Token popped, stack_top;

    tok_stack_push(stack, tok_num1);
    tok_stack_push(stack, tok_add);
    tok_stack_push(stack, tok_num2);

    stack_top = tok_stack_peek(stack);
    asserteq_tok(stack_top, tok_num2);

    popped = tok_stack_pop(stack);
    stack_top = tok_stack_peek(stack);
    asserteq_tok(popped, tok_num2);
    asserteq_tok(stack_top, tok_add);
    
    popped = tok_stack_pop(stack);
    stack_top = tok_stack_peek(stack);
    asserteq_tok(popped, tok_add);
    asserteq_tok(stack_top, tok_num1);

    popped = tok_stack_pop(stack);
    stack_top = tok_stack_peek(stack);
    bool is_empty = tok_stack_is_empty(stack);
    asserteq_tok(popped, tok_num1);
    asserteq_tok(stack_top, tok_end);
    asserteq(is_empty, true);
  }

  it("check for empty stack") {
    bool is_empty = tok_stack_is_empty(stack);
    asserteq(is_empty, true);    
  }

  it("check for full stack") {
    bool is_full;
    for (int i = 0; i < STACK_END; i++) {
      tok_stack_push(stack, tok_num1);
    }

    is_full = tok_stack_is_full(stack);
    asserteq(is_full, false);

    tok_stack_push(stack, tok_num1);
    is_full = tok_stack_is_full(stack);
    asserteq(is_full, true);

    tok_stack_push(stack, tok_num1);
  }
}

snow_main();
