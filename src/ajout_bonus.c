#include "../include/ajout_bonus.h"
#include <stdlib.h>

BonusType bonus_present(const Grid *grid, Position p)
{
    BonusType bonus = BONUS_NONE;

    if (p.x >= 0 && p.x < grid->width &&
        p.y >= 0 && p.y < grid->height)
        bonus = grid->cells[p.y][p.x].bonus;

    return bonus;
}

void faire_apparaitre_bonus(Grid *grid, Position p)
{
    if (p.x >= 0 && p.x < grid->width &&
        p.y >= 0 && p.y < grid->height &&
        grid->cells[p.y][p.x].terrain == TERRAIN_EMPTY &&
        grid->cells[p.y][p.x].bonus == BONUS_NONE &&
        rand() % 100 < BONUS_PROBABILITY) {
        grid->cells[p.y][p.x].bonus =
            (BonusType)(BONUS_MORE_BOMBS + rand() % 4);
    }
}

void ajout_bonus(Grid *grid, Joueur *j)
{
    BonusType bonus = bonus_present(grid, j->p);

    if (bonus != BONUS_NONE) {
        switch (bonus) {
        case BONUS_MORE_BOMBS:
            if (j->nb_bombe_max < MAX_BOMBS)
                j->nb_bombe_max++;
            break;
        case BONUS_MORE_EXPLOSION:
            if (j->explosion.taille_explosion < MAX_EXPLOSION)
                j->explosion.taille_explosion++;
            break;
        case BONUS_SPECIAL_DESTRUCTION:
            if (j->nb_special_destruction < MAX_BOMBS)
                j->nb_special_destruction++;
            break;
        case BONUS_SPECIAL_SQUARE:
            if (j->nb_special_square < MAX_BOMBS)
                j->nb_special_square++;
            break;
        case BONUS_NONE:
            break;
        }

        if (j->p.x >= 0 && j->p.x < grid->width &&
            j->p.y >= 0 && j->p.y < grid->height)
            grid->cells[j->p.y][j->p.x].bonus = BONUS_NONE;
    }
}
