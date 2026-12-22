CC=       gcc
AR=       ar rcs
RM=       rm -rf

STD ?=    gnu17
WARNS=    -Wall -Wextra -Werror -Wconversion
CFLAGS=   -std=$(STD) $(WARNS) $(MYCFLAGS)

ifeq ($(STRICT),1)
  WARNS+= -Wpedantic
  STD= c89
  CFLAGS+= -DANSIC
endif


SRC= exec.c vyt2.c
OBJ= $(SRC:.c=.o)
TRG= libvyt2.a


$(TRG): $(OBJ)
	$(AR) $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

perf: $(TRG)
perf: CFLAGS+= -O3 -march=native

debug: $(TRG)
debug: CFLAGS+= -Og -g -fsanitize=undefined,address

clean:
	$(RM) $(TRG) $(OBJ)

.PHONY: clean perf debug
