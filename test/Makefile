CC=       gcc
CFLAGS=   -std=gnu99 -Wall -Werror
LDFLAGS=


test: test.o ../libvyt2/libvyt2.a
	$(CC) $(LDFLAGS) -o $@ $^

../libvyt2/libvyt2.a:
	$(MAKE) -C$(@D) debug

clean:
	$(RM) test test.o

.PHONY: clean
