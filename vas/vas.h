/*
 * vas -- A dedicated assembler for vyt2.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VAS_H_
#define VAS_H_ 1

typedef struct {
  char *src;
  int len;
  int pos;
  int line;
  int col;
  int vcol;
  char is_eof;
} lexer_t;

typedef enum {
  T_INV,
  T_EOF,
  T_OP,
} ttype_t;

typedef struct {
  lexer_t *L;
  ttype_t type;
  char *src;
  int len;
  int pos;
  int line;
  int col;
  int vcol;
} token_t;

/* Initialize lexer. */
void lex_init(lexer_t *L, char *src, int len);

/* Get next token. */
void lex_next(lexer_t *L, token_t *T);

/* Returns whethee it's already eof. */
#define lex_iseof(L) ((L)->is_eof)

/* Print token. */
void print_token(token_t *T);

/* Returns the number of bytes generated. 0 means done. */
int codegen(lexer_t *L, void *buf, int size);

#endif /* VAS_H_ */
