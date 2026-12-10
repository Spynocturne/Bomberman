#ifndef PARTIE_H
#define PARTIE_H
/**
 * @file partie.h
 * @brief Interface de la boucle principale d'une partie.
 */

#include "grille.h"
#include "joueur.h"
#include "affichage_grille.h"

/**
 * @brief Execute une partie jusqu'a la sortie, la defaite ou la fin du temps.
 * @param grille Grille de jeu modifiee pendant la partie.
 * @param joueur Joueur dont l'etat et le score sont mis a jour.
 * @param assets Ressources graphiques chargees puis liberees par la boucle.
 * @param emplacement Emplacement de sauvegarde courant.
 */
void jouer_partie(
    Grid *grille,
    Joueur *joueur,
    Assets_Grille *assets,
    int *emplacement
);

#endif
