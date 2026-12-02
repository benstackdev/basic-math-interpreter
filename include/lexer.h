typedef enum TOKEN_TYPE { NUM, ADD, SUB, MUL, DIV, LBR, RBR, END } TOKEN_TYPE;

typedef struct Token Token;

struct Token {
  enum TOKEN_TYPE type;
  long double value;  
};

void tokenize(char* in, Token* tokens);
void print_tokens(Token* tokens);
