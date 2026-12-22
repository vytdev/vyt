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


SRC= exec.c vyt.c
OBJ= $(SRC:.c=.o)
DEP= $(OBJ:.o=.d)
TRG= libvyt.a


default: release

$(TRG): $(OBJ)
	$(AR) $@ $^

%.o: %.c
	$(CC) -MMD -MP $(CFLAGS) -c -o $@ $<

release: $(TRG)
release: CFLAGS+= -O3 -march=native

debug: $(TRG)
debug: CFLAGS+= -Og -g -fsanitize=undefined,address

clean:
	$(RM) $(TRG) $(OBJ) $(DEP)

.PHONY: clean perf debug help

-include $(DEP)


help:
	@echo 'Targets:'
	@echo '  default     Default build (set to release).'
	@echo '  release     Optimized distribution build.'
	@echo '  debug       Development build.'
	@echo
	@echo '  clean       Remove generated files.'
	@echo '  help        Show this help.'
	@echo
	@echo 'Set STRICT=1 for ANSI C build.'
	@echo 'Set STD=... to the desired C standard.'
	@echo 'Set MYCFLAGS=... for custom flags.'
