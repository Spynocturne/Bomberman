#include "../include/ajout_bonus.h"
/*je suppose qu'on a 3 type de bouus*/
/* renvoie le bonus de la case*/
BonusType bonus_present(Grid*grid, position p){
    if (grid->cells[p.x][p.y].terrain == TERRAIN_EMPTY && rand() % 100 < BONUS_PROBABILITY) {
        return (BonusType)(rand() % 3); /*renvoie n'importe quel bonus sur les 3 propose*/
    }
    return BONUS_NONE;
}

/*donne le bonus au joueur et supr le bonus du plateau*/
void ajout_bonus(Grid*grid, Joueur j);
