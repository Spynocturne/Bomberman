#ifndef FIN_PARTIE_H
#define FIN_PARTIE_H

/**
 * @file fin_partie.h
 * @brief Ecrans de victoire et de defaite.
 */

/** @brief Affiche l'ecran de victoire et attend le choix du joueur.
 *  @param niveau Numero du niveau termine.
 *  @return 1 lorsque le joueur selectionne le niveau suivant.
 */
int afficher_victoire(int niveau);
/** @brief Affiche l'ecran de defaite avec le score final.
 *  @param score Score final du joueur.
 */
void afficher_defaite(int score);

#endif