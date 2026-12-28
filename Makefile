
MODE=   release    # 'debug' or 'release'

CC=     gcc
AR=     ar rcs
RM=     rm -f

STD=    gnu17

MYCFLAGS=     -Wextra -Werror -Wconversion
CFLAGS=       -MMD -MP -std=$(STD) -Wall $(MYCFLAGS)

REL_CFLAGS=   -O2 -march=native -fno-stack-protector
DBG_CFLAGS=   -Og -g -fsanitize=undefined -fno-sanitize-recover=all

ifeq ($(COMPAT),1)
  STD=        c89
  CFLAGS+=    -Wpedantic -DVYT_COMPAT
endif



SRC= \
    vyt.c \
		mem.c \
		mem_paging.c

OBJ= $(SRC:.c=.o)
DEP= $(OBJ:.o=.d)
TRG= libvyt.a


default: $(MODE)
release debug: $(TRG)

release: CFLAGS+= $(REL_CFLAGS)
debug:   CFLAGS+= $(DBG_CFLAGS)


$(TRG): $(OBJ)
	$(AR) $@ $?

-include $(DEP)


.PHONY: clean help echo

clean:
	$(RM) $(OBJ) $(DEP) $(TRG)

help:
	@echo 'Targets:'
	@echo '  default     Set to: $(MODE)'
	@echo '  release     Optimized dist build.'
	@echo '  debug       Development build.'
	@echo
	@echo '  clean       Remove generated files.'
	@echo '  help        Show this help.'
	@echo '  echo        Show make vars.'
	@echo
	@echo 'Set COMPAT=1 for full compiler compat.'

echo:
	@echo 'MODE= $(MODE)'
	@echo
	@echo 'CC=   $(CC)'
	@echo 'AR=   $(AR)'
	@echo 'RM=   $(RM)'
	@echo
	@echo 'STD=  $(STD)'
	@echo
	@echo 'MYCFLAGS= $(MYCFLAGS)'
	@echo 'CFLAGS= $(CFLAGS)'
	@echo
	@echo 'REL_CFLAGS= $(REL_CFLAGS)'
	@echo 'DBG_CFLAGS= $(DBG_CFLAGS)'
