#ifndef PARTIE_H
#define PARTIE_H
#include "grille.h"
#include "joueur.h"
#include "affichage_grille.h"

void jouer_partie(
    Grid *grille,
    Joueur *joueur,
    Assets_Grille *assets,
    int *emplacement
);

#endif
