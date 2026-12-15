#include <stdlib.h>
#include <stdbool.h>

#define SNOW_ENABLED

#include "../../include/snow.h"
#include "../../include/parser.h"
#include "../../include/defs.h"

#define asserteq_tok(t1, t2)    \
asserteq((t1).type, (t2).type); \
asserteq((t1).value, (t2.value));

describe(parser) {
  Token infix[MAX_TOKEN_LENGTH];
  Token expected[MAX_TOKEN_LENGTH];
  Token actual[MAX_TOKEN_LENGTH];
  int exp_len;

  it("3 + 4 => 3 4 +") {
    exp_len = 4;
    
    infix[0] = (Token){NUM, 3};
    infix[1] = (Token){ADD, 1};
    infix[2] = (Token){NUM, 4};
    infix[3] = (Token){END, -1};
    
    expected[0] = (Token){NUM, 3};
    expected[1] = (Token){NUM, 4};
    expected[2] = (Token){ADD, 1};
    expected[3] = (Token){END, -1};

    parse_tokens(infix, actual);

    for(int i = 0; i < exp_len; i++) {
      asserteq_tok(expected[i], actual[i]);      
    }      
  }

  it("3 + 4 * 5 => 3 4 5 * +") {
    exp_len = 6;
    
    infix[0] = (Token){NUM, 3};
    infix[1] = (Token){ADD, 1};
    infix[2] = (Token){NUM, 4};
    infix[3] = (Token){MUL, 2};
    infix[4] = (Token){NUM, 5};
    infix[5] = (Token){END, -1};
    
    expected[0] = (Token){NUM, 3};
    expected[1] = (Token){NUM, 4};
    expected[2] = (Token){NUM, 5};
    expected[3] = (Token){MUL, 2};
    expected[4] = (Token){ADD, 1};
    expected[5] = (Token){END, -1};

    parse_tokens(infix, actual);

    for(int i = 0; i < exp_len; i++) {
      asserteq_tok(expected[i], actual[i]);      
    }      
  }

  it("5.4 - 6.3 / 8.21 => 5.4 6.3 8.21 / -") {
    exp_len = 6;
    
    infix[0] = (Token){NUM, 5.4};
    infix[1] = (Token){SUB, 1};
    infix[2] = (Token){NUM, 6.3};
    infix[3] = (Token){DIV, 2};
    infix[4] = (Token){NUM, 8.21};
    infix[5] = (Token){END, -1};
    
    expected[0] = (Token){NUM, 5.4};
    expected[1] = (Token){NUM, 6.3};
    expected[2] = (Token){NUM, 8.21};
    expected[3] = (Token){DIV, 2};
    expected[4] = (Token){SUB, 1};
    expected[5] = (Token){END, -1};

    parse_tokens(infix, actual);

    for(int i = 0; i < exp_len; i++) {
      asserteq_tok(expected[i], actual[i]);      
    }      
  }

  it("(3 + 4) * 5 = 3 4 + 5 *") {
    exp_len = 6;
    
    infix[0] = (Token){LBR, 0};
    infix[1] = (Token){NUM, 3};
    infix[2] = (Token){ADD, 1};
    infix[3] = (Token){NUM, 4};
    infix[4] = (Token){RBR, 0};
    infix[5] = (Token){MUL, 2};
    infix[6] = (Token){NUM, 5};
    infix[7] = (Token){END, -1};
    
    expected[0] = (Token){NUM, 3};
    expected[1] = (Token){NUM, 4};
    expected[2] = (Token){ADD, 1};
    expected[3] = (Token){NUM, 5};
    expected[4] = (Token){MUL, 2};
    expected[5] = (Token){END, -1};

    parse_tokens(infix, actual);

    for(int i = 0; i < exp_len; i++) {
      asserteq_tok(expected[i], actual[i]);      
    }      
  }

  it("(1 - (2.3 + 3.4) * 5) / 7.2 => 1 2.3 3.4 + 5 * - 7.2 /") {
    exp_len = 10;
    
    infix[0] = (Token){LBR, 0};
    infix[1] = (Token){NUM, 1};
    infix[2] = (Token){SUB, 1};
    infix[3] = (Token){LBR, 0};
    infix[4] = (Token){NUM, 2.3};
    infix[5] = (Token){ADD, 1};
    infix[6] = (Token){NUM, 3.4};
    infix[7] = (Token){RBR, 0};
    infix[8] = (Token){MUL, 2};
    infix[9] = (Token){NUM, 5};
    infix[10] = (Token){RBR, 0};
    infix[11] = (Token){DIV, 2};
    infix[12] = (Token){NUM, 7.2};
    infix[13] = (Token){END, -1};
    
    expected[0] = (Token){NUM, 1};
    expected[1] = (Token){NUM, 2.3};
    expected[2] = (Token){NUM, 3.4};
    expected[3] = (Token){ADD, 1};
    expected[4] = (Token){NUM, 5};
    expected[5] = (Token){MUL, 2};
    expected[6] = (Token){SUB, 1};
    expected[7] = (Token){NUM, 7.2};
    expected[8] = (Token){DIV, 2};
    expected[9] = (Token){END, -1};

    parse_tokens(infix, actual);

    for(int i = 0; i < exp_len; i++) {
      asserteq_tok(expected[i], actual[i]);      
    }      
  }
}

snow_main();
