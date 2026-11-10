CC = gcc
CFLAGS = -Wall -Wextra -Iinclude

programme: main.o lecture.o tri.o recherche.o
	$(CC) $(CFLAGS) -o programme main.o lecture.o tri.o recherche.o

main.o: src/main.c include/lecture.h include/tri.h include/recherche.h
	$(CC) $(CFLAGS) -c src/main.c -o main.o

lecture.o: src/lecture.c include/lecture.h
	$(CC) $(CFLAGS) -c src/lecture.c -o lecture.o

tri.o: src/tri.c include/tri.h include/lecture.h
	$(CC) $(CFLAGS) -c src/tri.c -o tri.o

recherche.o: src/recherche.c include/recherche.h include/lecture.h
	$(CC) $(CFLAGS) -c src/recherche.c -o recherche.o

clean:
	rm -f *.o programme
