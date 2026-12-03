#ifndef AFFICHAGE_GRILLE_H
#define AFFICHAGE_GRILLE_H
#include <MLV/MLV_all.h>
#include "grille.h"
#include "joueur.h"

typedef struct {
    MLV_Image *mur_indestructible;
    MLV_Image *mur_destructible;
    MLV_Image *sol;
    MLV_Image *personnage;
    MLV_Image *bombe;
    MLV_Image *mur_renforce;
    MLV_Image *debris;
    MLV_Image *explosion;
    MLV_Image *bombe_puissante;
    MLV_Image *bombe_carre;
    MLV_Image *bonus_bombes;
    MLV_Image *bonus_portee;
    MLV_Image *bonus_puissante;
    MLV_Image *bonus_carre;
} Assets_Grille;

void charger_assets_grille(Assets_Grille *assets); /* charge les assets */
void afficher_grille(Grid grille, Assets_Grille assets); /* affichage de 1er niveau */
void liberer_assets_grille(Assets_Grille *assets);
void afficher_joueur(Joueur j, Assets_Grille);

#endif
