#include "../include/ajout_bonus.h"
#include <stdlib.h>

/**
 * @file ajout_bonus.c
 * @brief Apparition aleatoire et collecte des bonus.
 */

/** @brief Retourne le bonus d'une position valide ou BONUS_NONE hors grille.
 *  @param grid Grille consultee.
 *  @param p Position examinee.
 *  @return Bonus de la case.
 */
BonusType bonus_present(const Grid *grid, Position p){
    BonusType bonus = BONUS_NONE;
    
    if (p.x >= 0 && p.x < grid->width && p.y >= 0 && p.y < grid->height){
        bonus = grid->cells[p.y][p.x].bonus;
    }
    return bonus;
}

/** @brief Fait apparaitre un bonus aleatoire si les conditions sont reunies.
 *  @param grid Grille modifiee si un bonus apparait.
 *  @param p Position candidate.
 */
void faire_apparaitre_bonus(Grid *grid, Position p) {
    if (p.x >= 0 && p.x < grid->width && p.y >= 0 && p.y < grid->height && grid->cells[p.y][p.x].terrain == TERRAIN_EMPTY && grid->cells[p.y][p.x].bonus == BONUS_NONE &&
        rand() % 100 < BONUS_PROBABILITY) {

        int tirage = rand() % 100;

        if (tirage < 30){
            grid->cells[p.y][p.x].bonus = BONUS_MORE_BOMBS;
        }
        else if (tirage < 60){
            grid->cells[p.y][p.x].bonus = BONUS_MORE_EXPLOSION;
        }
        else if (tirage < 85){
            grid->cells[p.y][p.x].bonus = BONUS_SPECIAL_DESTRUCTION;
        }
        else{
            grid->cells[p.y][p.x].bonus = BONUS_SPECIAL_SQUARE;
        }
    }
}

/** @brief Applique l'effet du bonus sous le joueur puis le retire.
 *  @param grid Grille dont le bonus est consomme.
 *  @param j Joueur dont les capacites sont augmentees.
 */
void ajout_bonus(Grid *grid, Joueur *j){
    BonusType bonus = bonus_present(grid, j->p);

    if (bonus != BONUS_NONE) {
        switch (bonus) {
        case BONUS_MORE_BOMBS:
            if (j->nb_bombe_max < MAX_BOMBS){
                j->nb_bombe_max++;
            }
            break;
        case BONUS_MORE_EXPLOSION:
            if (j->explosion.taille_explosion < MAX_EXPLOSION){
                j->explosion.taille_explosion++;
            }
            if (j->rayon_bombe_carre < MAX_RAYON_BOMBE_CARRE) {
                j->rayon_bombe_carre++;
            }
            break;
        case BONUS_SPECIAL_DESTRUCTION:
            if (j->nb_special_destruction < MAX_BOMBS){
                j->nb_special_destruction++;
            }
            break;
        case BONUS_SPECIAL_SQUARE:
            if (j->nb_special_square < MAX_BOMBS){
                j->nb_special_square++;
            }
            break;
        case BONUS_NONE:
            break;
            
        default:
            break;
        }

        if (j->p.x >= 0 && j->p.x < grid->width && j->p.y >= 0 && j->p.y < grid->height){
            grid->cells[j->p.y][j->p.x].bonus = BONUS_NONE;
        }
    }
}
