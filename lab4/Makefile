CC = gcc
CFLAGS = -Wall -Wextra -O2 -fPIC

all: libimpl1.so libimpl2.so prog1 prog2

libimpl1.so: impl1.c contracts.h
	$(CC) $(CFLAGS) -shared -o $@ impl1.c -lm
libimpl2.so: impl2.c contracts.h
	$(CC) $(CFLAGS) -shared -o $@ impl2.c -lm

# Программа №1: линковка с libimpl1 на этапе компиляции
prog1: prog1.c common_io.h libimpl1.so
	$(CC) -Wall -Wextra -O2 -o $@ prog1.c -L. -limpl1 -Wl,-rpath,'$$ORIGIN'

# Программа №2: библиотеки не указываются при линковке (только -ldl)
prog2: prog2.c common_io.h
	$(CC) -Wall -Wextra -O2 -o $@ prog2.c -ldl

clean:
	rm -f *.so prog1 prog2
