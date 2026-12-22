CC=       gcc
CFLAGS=   -std=gnu99 -Wall -Werror
LDFLAGS=

VAS= ../vas/vas
LIBVYT2= ../libvyt2/libvyt2.a

TESTS= $(wildcard *.vas)
BINS= $(TESTS:.vas=.bin)



targets: test $(BINS)


test: test.o $(LIBVYT2)
	$(CC) $(LDFLAGS) -o $@ $^

%.bin: %.vas | $(VAS)
	$(VAS) -o $@ $<

$(LIBVYT2):
	$(MAKE) -C$(@D) debug

$(VAS):
	$(MAKE) -C$(@D)

clean:
	$(RM) test test.o $(BINS)

.PHONY: clean
