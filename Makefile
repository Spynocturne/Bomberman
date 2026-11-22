
CC = gcc
CFLAGS = -Wall -W -std=c89 -pedantic -O2
INCLUDES = -Iinclude
MLV_CFLAGS = `pkg-config --cflags MLV`
MLV_LIBS = `pkg-config --libs-only-other --libs-only-L --libs-only-l MLV`

COMPIL = $(CC) -c $(CFLAGS) $(INCLUDES) $(MLV_CFLAGS)

OBJ = build/affichage_grille.o build/ajout_bonus.o build/ancien_mov.o build/controle.o build/gestion_bombe.o build/grille.o build/joueur.o build/main.o build/menu.o build/temp.o

Bomberman: $(OBJ)
	$(CC) -o Bomberman $(OBJ) $(MLV_LIBS)

build/main.o: src/main.c
	$(COMPIL) src/main.c -o build/main.o

build/affichage_grille.o: src/affichage_grille.c
	$(COMPIL) src/affichage_grille.c -o build/affichage_grille.o

build/ajout_bonus.o: src/ajout_bonus.c
	$(COMPIL) src/ajout_bonus.c -o build/ajout_bonus.o

build/ancien_mov.o: src/ancien_mov.c
	$(COMPIL) src/ancien_mov.c -o build/ancien_mov.o

build/controle.o: src/controle.c
	$(COMPIL) src/controle.c -o build/controle.o

build/gestion_bombe.o: src/gestion_bombe.c
	$(COMPIL) src/gestion_bombe.c -o build/gestion_bombe.o

build/grille.o: src/grille.c
	$(COMPIL) src/grille.c -o build/grille.o

build/joueur.o: src/joueur.c
	$(COMPIL) src/joueur.c -o build/joueur.o

build/menu.o: src/menu.c
	$(COMPIL) src/menu.c -o build/menu.o

build/temp.o: src/temp.c
	$(COMPIL) src/temp.c -o build/temp.o

clean:
	rm -rf build/*.o *~ Bomberman

.PHONY: clean
