#ifndef GESTION_BOMBE_SPECIAL_H
#define GESTION_BOMBE_SPECIAL_H

#include "gestion_bombe.h"

void explosion_carre(Grid *grid, Joueur *j, Position p, int portee);
void explosion_puissante(Grid *grid, Joueur *j, Position p, int portee);

TerrainType result_explosion_puissante(TerrainType terrain);

#endif
