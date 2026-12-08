#ifndef GESTION_SCORE_H
#define GESTION_SCORE_H

/**
 * @file gestion_score.h
 * @brief Enregistrement et affichage du score pendant la partie.
 */

#include "joueur.h"

/** @brief Demande le nom du joueur et ajoute son score au classement.
 *  @param joueur Joueur dont le score est enregistre.
 */
void enregistrer_score(Joueur *joueur);
/** @brief Affiche le score courant dans la fenetre du jeu.
 *  @param score Valeur a afficher.
 */
void afficher_score_joueur(int score);

#endif
