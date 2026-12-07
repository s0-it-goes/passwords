app: crypto.o passgen.o ui.o vault.o main.o
	gcc crypto.o passgen.o ui.o vault.o main.o -o app

main.o: scripts/main.c headers/ui.h headers/vault.h headers/passgen.h
	gcc -c scripts/main.c -o main.o

vault.o: scripts/vault.c headers/vault.h headers/crypto.h
	gcc -c scripts/vault.c -o vault.o

crypto.o: scripts/crypto.c headers/crypto.h
	gcc -c scripts/crypto.c -o crypto.o

passgen.o: scripts/passgen.c headers/passgen.h
	gcc -c scripts/passgen.c -o passgen.o

ui.o: scripts/ui.c headers/ui.h headers/passgen.h
	gcc -c scripts/ui.c -o ui.o

clean:
	rm -f *.o app