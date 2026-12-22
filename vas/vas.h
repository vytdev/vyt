/*
 * vas -- A dedicated assembler for vyt2.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VAS_H_
#define VAS_H_ 1


#include <inttypes.h>
#include <stdio.h>
#include <stdint.h>

#include "../libvyt2/inst.h"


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
  T_NUMBER,
  T_LINE,
  T_DASH,
  _ttype_count,
} ttype_t;

extern const char *ttype_name[_ttype_count];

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

/* require T as a token of type 'expect' */
void expect(token_t *T, ttype_t expect);

/* Print token. */
void print_token(token_t *T);

/* Returns the number of bytes generated. 0 means done. */
int codegen(lexer_t *L, void *buf, int size);

/* parse T_NUMBER token */
uint64_t parse_num(token_t *T);


/* defines an op assembler method */
#define DEF_ASM(name) uint32_t opass_##name (lexer_t *L, token_t *T)


#define D(m,e,o) DEF_ASM(m);
#include "../libvyt2/opcodes.h"
#undef D

#endif /* VAS_H_ */
