#ifndef MENU_CHARGER_PARTIE_H
#define MENU_CHARGER_PARTIE_H

/**
 * @file menu_charger_partie.h
 * @brief Interface du menu de chargement d'une sauvegarde.
 */

#include "sauvegarde.h"

/**
 * @brief Affiche les sauvegardes disponibles et charge celle selectionnee.
 * @param grille Grille recevant la partie chargee.
 * @param joueur Joueur recevant les donnees chargees.
 * @return Numero de l'emplacement charge, ou 0 en cas d'annulation ou d'echec.
 */
int afficher_menu_charger_partie(Grid *grille, Joueur *joueur);

#endif
