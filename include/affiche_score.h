#ifndef AFFICHIE_SCORE_H
#define AFFICHE_SCORE_H
/**
 * @file affiche_score.h
 * @brief Interface graphique du classement avec scores.
 */

#include "score.h"

/** @brief Affiche les entrees du classement dans la fenetre MLV.
 *  @param tab Tableau des scores a afficher.
 *  @param n Nombre d'entrees du tableau.
 */
void afficher_score(Score tab[], int n);

#endif