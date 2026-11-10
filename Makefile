
CC = gcc
CFLAGS = -Wall -Wextra

programme: main.o lecture.o tri.o recherche.o
	$(CC) $(CFLAGS) -o programme main.o lecture.o tri.o recherche.o

main.o: main.c lecture.h tri.h recherche.h
	$(CC) $(CFLAGS) -c main.c

lecture.o: lecture.c lecture.h
	$(CC) $(CFLAGS) -c lecture.c

tri.o: tri.c tri.h lecture.h
	$(CC) $(CFLAGS) -c tri.c

recherche.o: recherche.c recherche.h lecture.h
	$(CC) $(CFLAGS) -c recherche.c

clean:
	rm -f *.o programme
