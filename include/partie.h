#ifndef PARTIE_H
#define PARTIE_H

/**
 * @file partie.h
 * @brief Interface de la gestion d'une partie.
 */

#include <time.h>
#include "grille.h"
#include "joueur.h"
#include "affichage_grille.h"

#define TEMPS_LIMITE 300

/**
 * @brief Etat du joueur entre deux cases.
 */
typedef struct {
    int active;
    int frame;
    int depart_x;
    int depart_y;
} Animation_Joueur;

/* gestion de la pause */
int gerer_pause(Grid *grille, Joueur *joueur, int *emplacement, int *delai_deplacement, Animation_Joueur *animation, time_t *debut_jeu);

/* gestion de la fin de niveau */
void gerer_fin_de_frame(Grid *grille, Joueur *joueur, int *quitter, int *niveau, time_t *debut_jeu, int *temps_jeu, int *delai_deplacement, Animation_Joueur *animation);

/* traitement d'une image */
void traiter_image(Grid *grille, Joueur *joueur, Assets_Grille *assets, int *emplacement, int *quitter_partie, int *delai_deplacement, Animation_Joueur *animation, time_t *debut_jeu, int *temps_jeu, int *temps_termine, int *niveau);

#endif