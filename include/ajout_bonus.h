#ifndef ajout_bonus_H
#define ajout_bonus_H
#define BONUS_PROBABILITY 30

#include "joueur.h"
#include "grille.h"

/* ***************************************************
******************      FONCTION     ****************
*************************************************** */

/* renvoie le bonus present sur une case */
BonusType bonus_present(const Grid *grid, Position p);

/* fait apparaitre un bonus sur une case vide selon la probabilite du jeu */
void faire_apparaitre_bonus(Grid *grid, Position p);

/* applique au joueur et retire du plateau le bonus sous ses pieds */
void ajout_bonus(Grid *grid, Joueur *j);

#endif
