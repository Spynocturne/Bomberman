#ifndef ajout_bonus_H
#define ajout_bonus_H
#define BONUS_PROBABILITY 30

#include "joueur.h"
#include "grille.h"

/* ***************************************************
******************      FONCTION     ****************
*************************************************** */

/* renvoie le bonus de la case*/
BonusType bonus_present(Grid*grid, Position p);

/*donne le bonus au joueur et supr le bonus du plateau*/
void ajout_bonus(Grid*grid, Joueur*j);

#endif
