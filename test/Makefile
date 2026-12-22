CC=       gcc
CFLAGS=   -std=gnu99 -Wall -Werror
LDFLAGS=

VAS= vas
LIBVYT= ../libvyt.a

TESTS= $(wildcard *.vas)
BINS= $(TESTS:.vas=.bin)



targets: test $(BINS)


test: test.o $(LIBVYT)
	$(CC) $(LDFLAGS) -o $@ $^

%.bin: %.vas
	$(VAS) -o $@ $<

$(LIBVYT):
	$(MAKE) -C$(@D) debug

$(VAS):
	$(MAKE) -C$(@D)

clean:
	$(RM) test test.o $(BINS)

.PHONY: clean
