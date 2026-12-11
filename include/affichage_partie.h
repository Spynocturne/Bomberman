#ifndef AFFICHAGE_PARTIE_H
#define AFFICHAGE_PARTIE_H

#include <time.h>
#include "partie.h"

int afficher_frame(Grid *grille, Joueur *joueur, Assets_Grille *assets, Animation_Joueur *animation, time_t debut_jeu);

void attendre_fin_de_frame(struct timespec debut, struct timespec fin);

#endif