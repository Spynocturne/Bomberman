#include "../include/gestion_bombe.h"
#include "../include/grille.h"
#include "../include/joueur.h"
#include <time.h>

#define EXPLOSION_DURATION_FRAMES 12

int verif_pose_bombe(const Grid *grid, const Joueur *j, Position p)
{
    int valide = 0;

    if (p.x >= 0 && p.x < grid->width &&
        p.y >= 0 && p.y < grid->height) {
        if (j->nb_bombe_active < j->nb_bombe_max &&
            grid->cells[p.y][p.x].bombe.etat == BOMBE_INACTIVE &&
            grid->cells[p.y][p.x].terrain == TERRAIN_EMPTY)
            valide = 1;
    }

    return valide;
}

void poser_bombe(Grid *grid, Joueur *j, Position p)
{
    if (verif_pose_bombe(grid, j, p)) {
        grid->cells[p.y][p.x].bombe.etat = BOMBE_ACTIVE;
        grid->cells[p.y][p.x].bombe.joueur_id = j->id;
        grid->cells[p.y][p.x].bombe.heure_placement = time(NULL);
        grid->cells[p.y][p.x].bombe.touche = BOMBE_NON_TOUCHE;
        grid->cells[p.y][p.x].bombe.niv_explosion = j->explosion;
        j->nb_bombe_active++;
    }
}

int verif_explosion(Bombe b)
{
    return b.touche == BOMBE_TOUCHE ||
           difftime(time(NULL), b.heure_placement) >= BOMB_FUSE_SECONDS;
}

TerrainType result_explosion(TerrainType terrain)
{
    TerrainType resultat = terrain;

    switch (terrain) {
    case TERRAIN_WALL_REINFORCED:
        resultat = TERRAIN_WALL_CRACKED;
        break;
    case TERRAIN_WALL_INDESTRUCTIBLE:
        resultat = TERRAIN_WALL_INDESTRUCTIBLE;
        break;
    case TERRAIN_WALL_EXPLOSIVE:
    case TERRAIN_WALL_CRACKED:
    case TERRAIN_EMPTY:
        resultat = TERRAIN_EMPTY;
        break;
    case TERRAIN_RUBBLE:
        resultat = TERRAIN_RUBBLE;
        break;
    }

    return resultat;
}

static void explosion_direction_portee(
    Grid *grid, Position p, short sens, int portee);

static void explosion_portee(Grid *grid, Position p, int portee)
{
    short sens;

    for (sens = 1; sens <= 4; sens++)
        explosion_direction_portee(grid, p, sens, portee);
}

static void explosion_direction_portee(
    Grid *grid, Position p, short sens, int portee)
{
    int dx = 0;
    int dy = 0;
    int i;
    int x;
    int y;
    int continuer = 1;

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
    }

    for (i = 0; i <= portee && continuer; i++) {
        x = p.x + dx * i;
        y = p.y + dy * i;

        if (x < 0 || x >= grid->width ||
            y < 0 || y >= grid->height) {
            continuer = 0;
        } else if (grid->cells[y][x].terrain ==
                   TERRAIN_WALL_INDESTRUCTIBLE) {
            continuer = 0;
        } else {
            grid->cells[y][x].explosion_timer =
                EXPLOSION_DURATION_FRAMES;

            if (grid->cells[y][x].bombe.etat == BOMBE_ACTIVE)
                grid->cells[y][x].bombe.touche = BOMBE_TOUCHE;

            if (grid->cells[y][x].terrain == TERRAIN_WALL_EXPLOSIVE) {
                Position centre;

                grid->cells[y][x].terrain = TERRAIN_EMPTY;
                centre.x = x;
                centre.y = y;
                explosion_portee(grid, centre, portee);
                continuer = 0;
            } else if (grid->cells[y][x].terrain != TERRAIN_EMPTY &&
                       grid->cells[y][x].terrain != TERRAIN_RUBBLE) {
                grid->cells[y][x].terrain =
                    result_explosion(grid->cells[y][x].terrain);
                continuer = 0;
            }
        }
    }
}

void explosion_direction(Grid *grid, Position p, short sens)
{
    int portee;

    if (p.x >= 0 && p.x < grid->width &&
        p.y >= 0 && p.y < grid->height) {
        portee = grid->cells[p.y][p.x].bombe.niv_explosion.taille_explosion;
        explosion_direction_portee(grid, p, sens, portee);
    }
}

void explosion(Grid *grid, Position p)
{
    int portee;

    if (p.x >= 0 && p.x < grid->width &&
        p.y >= 0 && p.y < grid->height) {
        portee = grid->cells[p.y][p.x].bombe.niv_explosion.taille_explosion;
        explosion_portee(grid, p, portee);
    }
}

void gerer_bombes(Grid *grid, Joueur *j)
{
    int x;
    int y;

    for (y = 0; y < grid->height; y++) {
        for (x = 0; x < grid->width; x++) {
            if (grid->cells[y][x].explosion_timer > 0)
                grid->cells[y][x].explosion_timer--;
        }
    }

    for (y = 0; y < grid->height; y++) {
        for (x = 0; x < grid->width; x++) {
            if (grid->cells[y][x].bombe.etat == BOMBE_ACTIVE &&
                verif_explosion(grid->cells[y][x].bombe)) {
                Position p;

                p.x = x;
                p.y = y;
                explosion(grid, p);
                grid->cells[y][x].bombe.etat = BOMBE_INACTIVE;

                if (grid->cells[y][x].bombe.joueur_id == j->id &&
                    j->nb_bombe_active > 0)
                    j->nb_bombe_active--;
            }
        }
    }

    if (j->p.x >= 0 && j->p.x < grid->width &&
        j->p.y >= 0 && j->p.y < grid->height &&
        grid->cells[j->p.y][j->p.x].explosion_timer > 0)
        j->etat = JOUEUR_MORT;
}
