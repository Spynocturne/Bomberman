#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "grille.h"
#include "joueur.h"

int sauvegarder_partie(const Grid *grille, const Joueur *joueur);
int charger_partie(Grid *grille, Joueur *joueur);

#endif
