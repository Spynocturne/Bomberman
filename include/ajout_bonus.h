#ifndef GRILLE_H
#define GRILLE_H


#include "joueur.h"
#include "grille.h"

/****************************************************
******************      FONCTION     ****************
****************************************************/

/* renvoie le bonus de la case*/
BonusType bonus_present(Grid grid, position p);

/*donne le bonus au joueur et supr le bonus du plateau*/
void ajout_bonus(Grid grid, Joueur j);

#endif