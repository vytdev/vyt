#ifndef VAS_PARSE_H_
#define VAS_PARSE_H_

typedef struct {
  char *src;
  int len;
  int pos;
  int line;
  int col;
  int vcol;
} lexer_t;

typedef enum {
  T_INV,
  T_EOF,
  T_OP,
} ttype_t;

typedef struct {
  ttype_t type;
  char *src;
  int len;
  int pos;
  int line;
  int col;
  int vcol;
} token_t;


void lex_init(lexer_t *L, char *src, int len);
void lex_next(lexer_t *L, token_t *T);
void print_token(lexer_t *L, token_t *T);

#endif /* VAS_PARSE_H_ */
