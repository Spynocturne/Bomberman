#ifndef AFFICHAGE_GRILLE_H
#define AFFICHAGE_GRILLE_H
#include "grille.h"
#include <MLV/MLV_all.h>

typedef struct {
    MLV_Image *mur_indestructible;
    MLV_Image *mur_destructible;
    MLV_Image *sol;
} Assets_Grille;

void charger_assets_grille(Assets_Grille *assets); /* charge les assets */
void afficher_grille(Grid grille, Assets_Grille assets); /* affichage de 1er niveau */
void liberer_assets_grille(Assets_Grille *assets);

#endif
