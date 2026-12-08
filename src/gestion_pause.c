#include "../include/gestion_pause.h"

/**
 * @file gestion_pause.c
 * @brief Ajustement des fusees apres une pause.
 */

/**
 * @brief Ajoute la duree de pause a l'heure de pose de chaque bombe active.
 * @param grille Grille contenant les bombes a ajuster.
 * @param decalage Duree de pause en secondes.
 */
void decaler_horloges_bombes(Grid *grille, time_t decalage)
{
    int x;
    int y;

    for (y = 0; y < grille->height; y++) {
        for (x = 0; x < grille->width; x++) {

            Bombe *bombe = &grille->cells[y][x].bombe;

            if (bombe->etat == BOMBE_ACTIVE) {
                bombe->heure_placement += decalage;
            }
        }
    }
}
