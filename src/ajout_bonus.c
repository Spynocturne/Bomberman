#include "../include/ajout_bonus.h"
#include <stdlib.h>
/*je suppose qu'on a 3 type de bouus*/
/* renvoie le bonus de la case*/
BonusType bonus_present(Grid*grid, position p){
    BonusType bonus;
    if (grid->cells[p.x][p.y].terrain == TERRAIN_EMPTY && rand() % 100 < BONUS_PROBABILITY){
        bonus = (BonusType)(rand() % 5); /*la variable prend un bonus aleatoire de du enum BonusType*/
    }
    else{
        bonus = BONUS_NONE; /*si la probabilite n'est pas vrai alors bonus prend BONUS_NONE*/
    }
    grid->cells[p.x][p.y].bonus = bonus; /*permet d'attribue a la case le bonus  */
    return bonus;
}
/*donne le bonus au joueur et supr le bonus du plateau*/
void ajout_bonus(Grid*grid, Joueur j){
    BonusType bonus = bonus_present(grid, j.p);
    if(bonus != BONUS_NONE){
        switch(bonus){
        case BONUS_MORE_BOMBS:
            j->nb_bombe_max += 10;
            break;
        case BONUS_MORE_EXPLOSION :
            j->explosion += 1;
            break:
        case BONUS_INVINCIBLE :
            
            break:
        case BONUS_SPECIAL_DESTRUCTION :

            break:
        case BONUS_SPECIAL_SQUARE:

            break:
        default:
            
            
        }
    }
    grid->cells[j.p.x][j.p.y].terrain = TERRAIN_EMPTY;
}
