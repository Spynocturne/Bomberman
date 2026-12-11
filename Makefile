CC = gcc
CFLAGS = -Wall -W -std=c89 -pedantic -O2
INCLUDES = -Iinclude
MLV_CFLAGS = `pkg-config --cflags MLV`
MLV_LIBS = `pkg-config --libs-only-other --libs-only-L --libs-only-l MLV`

COMPIL = $(CC) -c $(CFLAGS) $(INCLUDES) $(MLV_CFLAGS)

OBJ = build/affichage_grille.o build/ajout_bonus.o build/btn_chg_partie.o build/btn_meilleur_score.o build/btn_nv_partie.o build/btn_quitter.o build/controle.o build/gestion_bombe.o build/gestion_bombe_special.o build/gestion_pause.o build/gestion_score.o build/grille.o build/joueur.o build/main.o build/menu.o build/menu_pause.o build/menu_charger_partie.o build/menu_sauvegarder_partie.o build/sauvegarde.o build/temp.o build/niveau.o build/score.o build/affiche_score.o build/partie.o build/gestion_victoire.o build/affiche_victoire.o build/affichage_partie.o build/commandes_partie.o

Bomberman: $(OBJ)
	$(CC) -o Bomberman $(OBJ) $(MLV_LIBS)

build/main.o: src/main.c
	$(COMPIL) src/main.c -o build/main.o

build/affichage_grille.o: src/affichage_grille.c
	$(COMPIL) src/affichage_grille.c -o build/affichage_grille.o

build/ajout_bonus.o: src/ajout_bonus.c
	$(COMPIL) src/ajout_bonus.c -o build/ajout_bonus.o

build/btn_chg_partie.o: src/btn_chg_partie.c
	$(COMPIL) src/btn_chg_partie.c -o build/btn_chg_partie.o

build/btn_meilleur_score.o: src/btn_meilleur_score.c
	$(COMPIL) src/btn_meilleur_score.c -o build/btn_meilleur_score.o

build/btn_nv_partie.o: src/btn_nv_partie.c
	$(COMPIL) src/btn_nv_partie.c -o build/btn_nv_partie.o

build/btn_quitter.o: src/btn_quitter.c
	$(COMPIL) src/btn_quitter.c -o build/btn_quitter.o

build/controle.o: src/controle.c
	$(COMPIL) src/controle.c -o build/controle.o

build/gestion_bombe.o: src/gestion_bombe.c
	$(COMPIL) src/gestion_bombe.c -o build/gestion_bombe.o

build/gestion_bombe_special.o: src/gestion_bombe_special.c
	$(COMPIL) src/gestion_bombe_special.c -o build/gestion_bombe_special.o

build/gestion_pause.o: src/gestion_pause.c
	$(COMPIL) src/gestion_pause.c -o build/gestion_pause.o

build/gestion_score.o: src/gestion_score.c
	$(COMPIL) src/gestion_score.c -o build/gestion_score.o

build/grille.o: src/grille.c
	$(COMPIL) src/grille.c -o build/grille.o

build/joueur.o: src/joueur.c
	$(COMPIL) src/joueur.c -o build/joueur.o

build/menu.o: src/menu.c
	$(COMPIL) src/menu.c -o build/menu.o

build/menu_pause.o: src/menu_pause.c
	$(COMPIL) src/menu_pause.c -o build/menu_pause.o

build/menu_charger_partie.o: src/menu_charger_partie.c
	$(COMPIL) src/menu_charger_partie.c -o build/menu_charger_partie.o

build/menu_sauvegarder_partie.o: src/menu_sauvegarder_partie.c
	$(COMPIL) src/menu_sauvegarder_partie.c -o build/menu_sauvegarder_partie.o

build/sauvegarde.o: src/sauvegarde.c
	$(COMPIL) src/sauvegarde.c -o build/sauvegarde.o

build/temp.o: src/temp.c
	$(COMPIL) src/temp.c -o build/temp.o

build/niveau.o: src/niveau.c
	$(COMPIL) src/niveau.c -o build/niveau.o

build/score.o: src/score.c
	$(COMPIL) src/score.c -o build/score.o

build/affiche_score.o: src/affiche_score.c
	$(COMPIL) src/affiche_score.c -o build/affiche_score.o

build/partie.o: src/partie.c
	$(COMPIL) src/partie.c -o build/partie.o

build/gestion_victoire.o: src/gestion_victoire.c
	$(COMPIL) src/gestion_victoire.c -o build/gestion_victoire.o

build/affiche_victoire.o: src/affiche_victoire.c
	$(COMPIL) src/affiche_victoire.c -o build/affiche_victoire.o

build/affichage_partie.o: src/affichage_partie.c
	$(COMPIL) src/affichage_partie.c -o build/affichage_partie.o

build/commandes_partie.o: src/commandes_partie.c
	$(COMPIL) src/commandes_partie.c -o build/commandes_partie.o

clean:
	rm -rf build/*.o *~ Bomberman