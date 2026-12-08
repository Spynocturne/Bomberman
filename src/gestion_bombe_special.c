#include "../include/gestion_bombe_special.h"
#include "../include/ajout_bonus.h"
#include "../include/gestion_bombe.h"

#define EXPLOSION_DURATION_FRAMES 12

TerrainType result_explosion_puissante(TerrainType terrain)
{
    TerrainType resultat = TERRAIN_EMPTY;

    if (terrain == TERRAIN_WALL_INDESTRUCTIBLE)
        resultat = TERRAIN_WALL_INDESTRUCTIBLE;
    else if (terrain == TERRAIN_RUBBLE)
        resultat = TERRAIN_RUBBLE;

    return resultat;
}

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

void explosion_puissante(
    Grid *grid, Joueur *j, Position p, int portee)
{
    short sens;

    for (sens = 1; sens <= 4; sens++)
        explosion_puissante_direction(grid, j, p, sens, portee);
}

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

