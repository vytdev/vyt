#include <ctype.h>
#include <stdio.h>
#include "parse.h"


void lex_init(lexer_t *L, char *src, int len)
{
  L->src = src;
  L->len = len;
  L->pos = 0;
  L->line = 1;
  L->col = 0;
  L->vcol = 0;
}


const int tabstop = 8;

static char increment(lexer_t *L)
{
  char ch = L->src[L->pos++];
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
  T->src  = L->src + L->pos;
  T->len  = 0;
  T->pos  = L->pos;
  T->line = L->line;
  T->col  = L->col;
  T->vcol = L->vcol;
}


void print_token(lexer_t *L, token_t *T)
{
  char *start = L->src;
  char *end = L->src + L->len;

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
  printf("\n     |");
  for (int i = 0; i < T->vcol; i++)
    fputc(' ', stdout);
  for (int i = 0; i < T->len; i++)
    fputc('^', stdout);
  fputc('\n', stdout);
}

#define for_ch(cond) \
  while (L->pos < L->len && (cond))

#define peek() \
  (L->src[L->pos])

#define consume_if(len, cond) \
  for_ch(1) {      \
    ch = peek();   \
    len++;         \
    if (!(cond))   \
      break;       \
    increment(L);  \
  }



static void read_op(lexer_t *L, token_t *T)
{
  int len = 0;
  char ch;
  T->type = T_OP;
  consume_if(len, isalnum(ch) || ch == '_');
  T->len = len;
}



static void read_invalid(lexer_t *L, token_t *T)
{
  int len = 0;
  char ch;
  T->type = T_INV;
  consume_if(len, !isspace(ch) && ch != ';');
  T->len = len;
}


void lex_next(lexer_t *L, token_t *T)
{
  char ch;
  while (L->pos < L->len) {

    /* skip comments */
    if (ch == ';')
      for_ch((ch = increment(L)) != '\n')
        ;;

    /* skip all spaces */
    for_ch(isspace(ch = increment(L)))
      ;;

    if (ch == ';')
      continue;

    create_token(L, T);

    if (isalpha(ch))
      return read_op(L, T);
    return read_invalid(L, T);
  }

  create_token(L, T);
  T->type = T_EOF;
}
