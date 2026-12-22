CC=       gcc
RM=       rm -rf

CFLAGS=   -std=gnu99 -Wall -Werror $(MYCFLAGS)
LDFLAGS=

SRC= main.c lexer.c gen.c num_parser.c $(wildcard ops/*.c)
OBJ= $(SRC:.c=.o)
TRG= vas

$(TRG): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

perf: $(TRG)
perf: CFLAGS+= -O3 -march=native

debug: $(TRG)
debug: CFLAGS+= -Og -g

clean:
	$(RM) $(TRG) $(OBJ)

.PHONY: clean perf debug
