#ifndef ajout_bonus_H
#define ajout_bonus_H
/**
 * @file ajout_bonus.h
 * @brief Apparition et application des bonus de jeu.
 */

#define BONUS_PROBABILITY 30 /**< Probabilite d'apparition d'un bonus, en pourcentage. */

#include "joueur.h"
#include "grille.h"

/** @brief Lit le bonus situe a une position valide.
 *  @param grid Grille consultee.
 *  @param p Position de la case.
 *  @return Bonus de la case, ou BONUS_NONE si la position est hors grille.
 */
BonusType bonus_present(const Grid *grid, Position p);

/** @brief Tente de faire apparaitre aleatoirement un bonus sur une case vide.
 *  @param grid Grille potentiellement modifiee.
 *  @param p Case ou le bonus peut apparaitre.
 */
void faire_apparaitre_bonus(Grid *grid, Position p);

/** @brief Applique au joueur le bonus de sa case et le retire du plateau.
 *  @param grid Grille dont le bonus est retire.
 *  @param j Joueur recevant l'effet du bonus.
 */
void ajout_bonus(Grid *grid, Joueur *j);

#endif
