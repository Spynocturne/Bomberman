#ifndef GESTION_BOMBE_SPECIAL_H
#define GESTION_BOMBE_SPECIAL_H

/**
 * @file gestion_bombe_special.h
 * @brief Effets speciaux d'explosion des bombes.
 */

#include "gestion_bombe.h"

/** @brief Declenche une explosion couvrant une zone carree.
 *  @param grid Grille modifiee.
 *  @param j Joueur credite des destructions.
 *  @param p Centre de l'explosion.
 *  @param portee Rayon de la zone, en cases.
 */
void explosion_carre(Grid *grid, Joueur *j, Position p, int portee);
/** @brief Propage une explosion puissante dans les quatre directions.
 *  @param grid Grille modifiee.
 *  @param j Joueur credite des destructions.
 *  @param p Centre de l'explosion.
 *  @param portee Portee de l'explosion, en cases.
 */
void explosion_puissante(Grid *grid, Joueur *j, Position p, int portee);

/** @brief Calcule l'etat d'un terrain apres une explosion puissante.
 *  @param terrain Type de terrain avant l'explosion.
 *  @return Type de terrain apres l'explosion.
 */
TerrainType result_explosion_puissante(TerrainType terrain);

#endif
