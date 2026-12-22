CC=       gcc
AR=       ar rcs
RM=       rm -rf

CFLAGS=   -std=gnu99 -Wall -Werror $(MYCFLAGS)

SRC= exec.c excep_vals.c
OBJ= $(SRC:.c=.o)
TRG= libvyt2.a

$(TRG): $(OBJ)
	$(AR) $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

perf: $(TRG)
perf: CFLAGS+= -O3 -march=native

debug: $(TRG)
debug: CFLAGS+= -Og -g

clean:
	$(RM) $(TRG) $(OBJ)

.PHONY: clean perf debug
