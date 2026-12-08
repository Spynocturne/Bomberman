#ifndef GESTION_PAUSE_H
#define GESTION_PAUSE_H

/**
 * @file gestion_pause.h
 * @brief Operations necessaires a la suspension temporelle du jeu.
 */

#include <time.h>
#include "grille.h"

/**
 * @brief Decale les heures de pose des bombes actives.
 *
 * Cette operation permet de ne pas faire avancer les fusees pendant une pause.
 *
 * @param grille Grille contenant les bombes.
 * @param decalage Duree de pause a ajouter, en secondes.
 */
void decaler_horloges_bombes(Grid *grille, time_t decalage);

#endif
