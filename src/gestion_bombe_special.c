#include "../include/gestion_bombe_special.h"
#include "../include/ajout_bonus.h"
#include "../include/gestion_bombe.h"

/**
 * @file gestion_bombe_special.c
 * @brief Calcul des explosions puissantes et carrees.
 */

/** @brief Duree d'affichage d'une explosion speciale, en images. */
#define EXPLOSION_DURATION_FRAMES 12

/** @brief Calcule le terrain resultant d'une explosion puissante.
 *  @param terrain Terrain initial.
 *  @return Terrain conserve ou transforme par l'explosion.
 */
TerrainType result_explosion_puissante(TerrainType terrain)
{
    TerrainType resultat = TERRAIN_EMPTY;

    if (terrain == TERRAIN_WALL_INDESTRUCTIBLE)
        resultat = TERRAIN_WALL_INDESTRUCTIBLE;
    else if (terrain == TERRAIN_RUBBLE)
        resultat = TERRAIN_RUBBLE;

    return resultat;
}

/** @brief Propage une branche d'explosion puissante.
 *  @param grid Grille modifiee.
 *  @param j Joueur credite des destructions.
 *  @param p Centre de la branche.
 *  @param sens Direction numerotee de 1 a 4.
 *  @param portee Portee maximale en cases.
 */
static void explosion_puissante_direction(
    Grid *grid, Joueur *j, Position p, short sens, int portee)
{
    int dx = 0;
    int dy = 0;
    int x;
    int y;
    int i;
    int continuer = 1;
    Position cible;

    switch (sens) {
    case 1:
        dx = -1;
        break;
    case 2:
        dx = 1;
        break;
    case 3:
        dy = 1;
        break;
    case 4:
        dy = -1;
        break;
    default:
        continuer = 0;
        break;
    }

    for (i = 0; i <= portee && continuer; i++) {
        TerrainType terrain;

        x = p.x + dx * i;
        y = p.y + dy * i;

        if (x < 0 || x >= grid->width ||
            y < 0 || y >= grid->height) {
            continuer = 0;
        } else if (grid->cells[y][x].terrain ==
                   TERRAIN_WALL_INDESTRUCTIBLE) {
            continuer = 0;
        } else {
            terrain = grid->cells[y][x].terrain;

            grid->cells[y][x].explosion_timer =
                EXPLOSION_DURATION_FRAMES;

            if (grid->cells[y][x].bombe.etat == BOMBE_ACTIVE)
                grid->cells[y][x].bombe.touche = BOMBE_TOUCHE;

            if (terrain == TERRAIN_WALL_EXPLOSIVE) {
                Position centre;

                grid->cells[y][x].terrain = TERRAIN_EMPTY;

                j->score += 100;

                centre.x = x;
                centre.y = y;

                explosion_puissante(grid, j, centre, portee);

            } else {
                grid->cells[y][x].terrain =
                    result_explosion_puissante(terrain);

                if (terrain == TERRAIN_WALL_CRACKED ||
                    terrain == TERRAIN_WALL_REINFORCED) {

                    cible.x = x;
                    cible.y = y;

                    faire_apparaitre_bonus(grid, cible);

                    j->score += 100;
                }
            }
        }
    }
}

/** @brief Declenche une explosion puissante sur les quatre axes.
 *  @param grid Grille modifiee.
 *  @param j Joueur credite des destructions.
 *  @param p Position de la bombe.
 *  @param portee Portee de l'explosion en cases.
 */
void explosion_puissante(
    Grid *grid, Joueur *j, Position p, int portee)
{
    short sens;

    for (sens = 1; sens <= 4; sens++)
        explosion_puissante_direction(grid, j, p, sens, portee);
}

/** @brief Applique une explosion en zone carree autour de son centre.
 *  @param grid Grille modifiee.
 *  @param j Joueur credite des destructions.
 *  @param p Centre de l'explosion.
 *  @param portee Rayon de la zone en cases.
 */
void explosion_carre(
    Grid *grid, Joueur *j, Position p, int portee)
{
    int x;
    int y;

    int debut_x = p.x - portee;
    int fin_x = p.x + portee;

    int debut_y = p.y - portee;
    int fin_y = p.y + portee;

    Position cible;

    for (y = debut_y; y <= fin_y; y++) {
        for (x = debut_x; x <= fin_x; x++) {

            if (x >= 0 && x < grid->width &&
                y >= 0 && y < grid->height &&
                grid->cells[y][x].terrain != TERRAIN_WALL_INDESTRUCTIBLE) {

                TerrainType terrain = grid->cells[y][x].terrain;

                grid->cells[y][x].explosion_timer =
                    EXPLOSION_DURATION_FRAMES;

                if (grid->cells[y][x].bombe.etat == BOMBE_ACTIVE)
                    grid->cells[y][x].bombe.touche = BOMBE_TOUCHE;

                if (terrain == TERRAIN_WALL_EXPLOSIVE) {

                    Position centre;

                    grid->cells[y][x].terrain = TERRAIN_EMPTY;

                    j->score += 100;

                    centre.x = x;
                    centre.y = y;

                    explosion_carre(grid, j, centre, portee);

                } else {

                    grid->cells[y][x].terrain =
                        result_explosion(terrain);

                    if (terrain == TERRAIN_WALL_CRACKED) {

                        cible.x = x;
                        cible.y = y;

                        faire_apparaitre_bonus(grid, cible);

                        j->score += 100;
                    }
                }
            }
        }
    }
}

