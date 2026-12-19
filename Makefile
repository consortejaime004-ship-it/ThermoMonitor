CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
MOD = sensores.c fila.c pilha.c estatisticas.c algoritmos.c ficheiros.c
HDR = sensores.h fila.h pilha.h estatisticas.h algoritmos.h ficheiros.h
all: monitor
monitor: main.c $(MOD) $(HDR)
	$(CC) $(CFLAGS) main.c $(MOD) -o $@ -lm
testes: testes.c $(MOD) $(HDR)
	$(CC) $(CFLAGS) testes.c $(MOD) -o $@ -lm
check: testes
	./testes
clean:
	rm -f monitor testes
.PHONY: all check clean
