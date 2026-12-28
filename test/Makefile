CFLAGS=  -std=gnu17 -Og -g -fsanitize=undefined
LDFLAGS= -Og -g -fsanitize=undefined

all: test bench_mem

test: test.o ../libvyt.a
../libvyt.a:
	$(MAKE) -C$(@D) debug

bench_mem: bench_mem.o ../libvyt.a
bench_mem: CFLAGS= -std=gnu17
