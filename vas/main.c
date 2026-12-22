#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "vas.h"


#define BUFFSIZE 4096

char *argv0 = NULL;
void show_help(void);

/* process a file */
void do_file(char *src, size_t len, FILE *out);

/* loads an entire file into one contiguous buffer */
void load_file(FILE *f, char **v_data, size_t *v_size);



int main(int argc, char **argv)
{
  char *outfile = "a.out";
  char *infile = NULL;
  int opt;

  argv0 = argv[0];

  while ((opt = getopt(argc, argv, "o:h")) != -1)
    switch (opt) {
      case 'o':
        outfile = optarg;
        break;
      case 'h':
        show_help();
        return 0;
      default:
        fprintf(stderr, "%s: Use '-h' for more info.\n", argv0);
        return 1;
    }

  if (argc > optind)
    infile = argv[optind];
  if (strcmp(infile, "-") == 0)
    infile = NULL;



  FILE *src_file = infile ? fopen(infile, "rb") : stdin;
  if (!src_file) {
    perror("fopen");
    return 1;
  }

  FILE *out_file = fopen(outfile, "wb");
  if (!out_file) {
    perror("fopen");
    return 1;
  }


  char *src;
  size_t size;
  load_file(src_file, &src, &size);
  fclose(src_file);

  do_file(src, size, out_file);

  return 0;
}



void do_file(char *src, size_t len, FILE *out)
{
  lexer_t L;
  lex_init(&L, src, len);

  int size, total_size = 0;
  static char buf[BUFFSIZE];
  while ((size = codegen(&L, buf, BUFFSIZE)) != 0) {
    if (fwrite(buf, 1, size, out) != size) {
      perror("fwrite");
      exit(1);
    }
    total_size += size;
  }

  printf("generated %u bytes\n", total_size);
}




void show_help(void)
{
  printf(
    "usage: %s [OPTIONS]... [SRCFILE | -]\n"
    "If SRCFILE is not present, or if -, read stdin.\n"
    "\n"
    "  -h          Show this help.\n"
    "  -o <name>   Write output to 'name' instead of a.out.\n"
    "\n"
    "vyt2 assembler\n", argv0);
}



void load_file(FILE *f, char **v_data, size_t *v_size)
{
  size_t pos = 0;
  static char buf[BUFFSIZE];

  char *data;
  size_t curr_alloc = 0;

  data = (char *)malloc(BUFFSIZE);
  if (!data) {
    perror("malloc");
    exit(1);
  }
  curr_alloc = BUFFSIZE;

  while (!feof(f)) {
    size_t got = fread(buf, 1, BUFFSIZE, f);

    if (curr_alloc - pos < got) {
      curr_alloc *= 2;
      data = (char *)realloc(data, curr_alloc);

      if (!data) {
        perror("realloc");
        exit(1);
      }
    }

    memcpy(data + pos, buf, got);
    pos += got;
  }

  *v_data = data;
  *v_size = pos;
}
