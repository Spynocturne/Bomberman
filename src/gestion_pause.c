#include "../include/gestion_pause.h"

/* Decaler les horloges des bombes actives */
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
