#include "../include/ajout_bonus.h"

/* renvoie le bonus de la case*/
BonusType bonus_present(Grid*grid, position p){
    if (grid->cells[p.x][p.y].terrain == TERRAIN_EMPTY && rand() % 100 < BONUS_PROBABILITY) {
        return (BonusType)(rand() % NB_BONUS_TYPES);
    }
    return BONUS_NONE;
}

/*donne le bonus au joueur et supr le bonus du plateau*/
void ajout_bonus(Grid*grid, Joueur j);
