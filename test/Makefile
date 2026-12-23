CFLAGS=  -Og -g -fsanitize=undefined
LDFLAGS= -Og -g -fsanitize=undefined
test: test.o ../libvyt.a
../libvyt.a:
	$(MAKE) -C$(@D) debug
