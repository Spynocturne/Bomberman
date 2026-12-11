#ifndef COMMANDES_PARTIE_H
#define COMMANDES_PARTIE_H

#include "partie.h"
#include "controls.h"

void gerer_action(ToucheClavier touche, Grid *grille, Joueur *joueur);

void gerer_deplacement(Grid *grille, Joueur *joueur, int *delai_deplacement, Animation_Joueur *animation);

#endif