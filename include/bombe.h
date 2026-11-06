#ifndef BOMBE_H
#define BOMBE_H

#include "grille.h"
#include <time.h>

#define BOMB_FUSE_SECONDS 3  /* temp entre placement et explosion */
#define MAX_BOMBS 10         /* nb max de bombes */
#define MIN_BOMBS 1
#define MAX_EXPLOSION 10
#define MAX_EXPLOSION 1

typedef struct {
    int x;
    int y;
    time_t heure_placement;
    int active;
    int niv_explosion;        /* la distance d'explosion de la bombe  */
} Bombe;

typedef struct {
    Bombe bombes[MAX_BOMBS];
    int demande_en_attente;  /* Demande de pose en attente */
    int demande_x;
    int demande_y;
} GestionBombes;

/* Initialise le gestionnaire de bombes */
void initialiser_bombes(GestionBombes *gestion);

/* Enregistre une demande de pose */
void demander_bombe(GestionBombes *gestion, int x, int y);

/* Place les bombes et vérifie les explosions */
void actualiser_bombes(
    GestionBombes *gestion,
    CellType grille[MAX_GRID_HEIGHT][MAX_GRID_WIDTH]
);

#endif