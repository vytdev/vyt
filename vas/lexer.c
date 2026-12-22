#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "vas.h"



const char *ttype_name[_ttype_count] = {
  [T_INV]    = "<invalid>",
  [T_EOF]    = "eof",
  [T_OP]     = "op",
  [T_NUMBER] = "number",
  [T_LINE]   = "line",
  [T_DASH]   = "dash",
};


void lex_init(lexer_t *L, char *src, int len)
{
  L->src = src;
  L->len = len;
  L->pos = 0;
  L->line = 1;
  L->col = 0;
  L->vcol = 0;
  L->is_eof = 0;
}


const int tabstop = 8;

static char increment(lexer_t *L, char ch)
{
  L->col++;

  switch (ch) {
    case '\n':
      L->line++;
      L->col = 0;
      /*fallthrough*/
    case '\r':
      L->vcol = 0;
      break;
    case '\t':
      L->vcol += tabstop - (L->vcol % tabstop);
      break;
    default:
      L->vcol++;
  }

  return ch;
}


static void create_token(lexer_t *L, token_t *T)
{
  T->L = L;
  T->src  = L->src + L->pos;
  T->len  = 0;
  T->pos  = L->pos;
  T->line = L->line;
  T->col  = L->col;
  T->vcol = L->vcol;
}


void print_token(token_t *T)
{
  char *start = T->L->src;
  char *end = T->L->src + T->L->len;

  /* work backward to find start of line */
  char *c = T->src;
  while (start < c && *(c-1) != '\n' && *(c-1) != '\r')
    c--;

  printf("%5d| ", T->line);

  /* print the source line */
  int vcol = 0;
  while (c < end) {
    char ch = *c++;

    if (ch == '\t') {
      int count = tabstop - (vcol % tabstop);
      vcol += count;
      while (count--)
        fputc(' ', stdout);
      continue;
    }

    if (ch == '\r' || ch == '\n')
      break;

    fputc(ch, stdout);
    vcol++;
  }

  /* print the marker */
  printf("\n     | ");
  for (int i = 0; i < T->vcol; i++)
    fputc(' ', stdout);
  for (int i = 0; i < T->len; i++)
    fputc('^', stdout);
  fputc('\n', stdout);
}


#define peek(n) \
  (L->src[L->pos + (n)])

#define fetch() \
  (L->src[L->pos++])

#define for_ch(ch, cond) \
  while (ch = peek(0), L->pos < L->len && (cond))

#define count_len(len) \
  ( ch = fetch(),      \
    increment(L, ch),  \
    ++len  )


static void do_digit(lexer_t *L, token_t *T)
{
  int len = 0;
  char ch = peek(0);
  T->type = T_NUMBER;

  if (ch == '0') {
    count_len(len);
    ch = peek(0);

    /* binary */
    if (ch == 'b') {
      count_len(len);
      for_ch(ch, ch == '0' || ch == '1')
        count_len(len);
    }

    /* hex */
    else if (ch == 'x' || ch == 'X') {
      count_len(len);
      for_ch(ch, ('0' <= ch && ch <= '9') ||
                 ('a' <= ch && ch <= 'f') ||
                 ('A' <= ch && ch <= 'F'))
        count_len(len);

    }

    /* octal */
    else {
      for_ch(ch, '0' <= ch && ch <= '7')
        count_len(len);

    }
  }

  /* base 10 */
  else
    for_ch(ch, '0' <= ch && ch <= '9')
      count_len(len);

  T->len = len;
}


void lex_next(lexer_t *L, token_t *T)
{
  int len = 0;
  char ch = peek(0);

  /* skip all spaces */
  for_ch(ch, isspace(ch) && ch != '\n')
    count_len(len);
  /* skip comments */
  if (ch == ';')
    for_ch(ch, ch != '\n')
      count_len(len);

  len = 0;
  create_token(L, T);

  if (L->pos >= L->len) {
    T->type = T_EOF;
    L->is_eof = 1;
    return;
  }

  if (ch == '\n') {
    T->type = T_LINE;
    T->len = count_len(len);
    return;
  }

  if (ch == '-') {
    T->type = T_DASH;
    T->len = count_len(len);
    return;
  }

  if (isalpha(ch)) {
    T->type = T_OP;
    for_ch(ch, isalnum(ch) || ch == '_')
      count_len(len);
    T->len = len;
    return;
  }

  if (isdigit(ch))
    return  do_digit(L, T);

  T->type = T_INV;
  for_ch(ch, !isspace(ch) && ch != ';')
    count_len(len);
  T->len = len;
}


void expect(token_t *T, ttype_t expect)
{
  if (T->type != expect) {
    printf("vas: expected '%s', got '%s'\n\n",
        ttype_name[expect], ttype_name[T->type]);
    print_token(T);
    exit(1);
  }
}
