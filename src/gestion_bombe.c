#include "../include/gestion_bombe.h"
#include "../include/gestion_bombe_special.h"
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/ajout_bonus.h"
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

static void poser_bombe_type(
    Grid *grid, Joueur *j, Position p, BombeType type)
{
    int disponible = verif_pose_bombe(grid, j, p);

    if (type == BOMBE_TYPE_PUISSANTE &&
        j->nb_special_destruction <= 0)
        disponible = 0;

    if (type == BOMBE_TYPE_CARREE &&
        j->nb_special_square <= 0)
        disponible = 0;

    if (disponible) {

        grid->cells[p.y][p.x].bombe.etat = BOMBE_ACTIVE;
        grid->cells[p.y][p.x].bombe.joueur_id = j->id;
        grid->cells[p.y][p.x].bombe.heure_placement = time(NULL);
        grid->cells[p.y][p.x].bombe.type = type;
        grid->cells[p.y][p.x].bombe.touche = BOMBE_NON_TOUCHE;
        grid->cells[p.y][p.x].bombe.niv_explosion = j->explosion;

        j->nb_bombe_active++;

        if (type == BOMBE_TYPE_PUISSANTE)
            j->nb_special_destruction--;

        else if (type == BOMBE_TYPE_CARREE)
            j->nb_special_square--;
    }
}

void poser_bombe(Grid *grid, Joueur *j, Position p)
{
    poser_bombe_type(grid, j, p, BOMBE_TYPE_NORMALE);
}

void poser_bombe_puissante(Grid *grid, Joueur *j, Position p)
{
    poser_bombe_type(grid, j, p, BOMBE_TYPE_PUISSANTE);
}

void poser_bombe_carre(Grid *grid, Joueur *j, Position p)
{
    poser_bombe_type(grid, j, p, BOMBE_TYPE_CARREE);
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
    Grid *grid, Joueur *j, Position p, short sens, int portee);

static void explosion_portee(
    Grid *grid, Joueur *j, Position p, int portee)
{
    short sens;

    for (sens = 1; sens <= 4; sens++)
        explosion_direction_portee(grid, j, p, sens, portee);
}

static void explosion_direction_portee(
    Grid *grid, Joueur *j, Position p, short sens, int portee)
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

                j->score += 100;

                centre.x = x;
                centre.y = y;

                explosion_portee(grid, j, centre, portee);

                continuer = 0;

            } else if (grid->cells[y][x].terrain != TERRAIN_EMPTY &&
                       grid->cells[y][x].terrain != TERRAIN_RUBBLE) {

                TerrainType terrain = grid->cells[y][x].terrain;

                grid->cells[y][x].terrain =
                    result_explosion(terrain);

                if (terrain == TERRAIN_WALL_CRACKED) {

                    Position cible;

                    cible.x = x;
                    cible.y = y;

                    faire_apparaitre_bonus(grid, cible);

                    j->score += 100;
                }

                continuer = 0;
            }
        }
    }
}

void explosion_direction(
    Grid *grid, Joueur *j, Position p, short sens)
{
    int portee;

    if (p.x >= 0 && p.x < grid->width &&
        p.y >= 0 && p.y < grid->height) {

        portee =
            grid->cells[p.y][p.x].bombe.niv_explosion.taille_explosion;

        explosion_direction_portee(grid, j, p, sens, portee);
    }
}

void explosion(Grid *grid, Joueur *j, Position p)
{
    int portee;

    if (p.x >= 0 && p.x < grid->width &&
        p.y >= 0 && p.y < grid->height) {

        portee =
            grid->cells[p.y][p.x].bombe.niv_explosion.taille_explosion;

        explosion_portee(grid, j, p, portee);
    }
}

void gerer_bombes(Grid *grid, Joueur *j)
{
    int x;
    int y;

    /* Gestion des durees d'explosion */
    for (y = 0; y < grid->height; y++) {

        for (x = 0; x < grid->width; x++) {

            if (grid->cells[y][x].explosion_timer > 0)
                grid->cells[y][x].explosion_timer--;
        }
    }

    /* Gestion des explosions */
    for (y = 0; y < grid->height; y++) {

        for (x = 0; x < grid->width; x++) {

            if (grid->cells[y][x].bombe.etat == BOMBE_ACTIVE &&
                verif_explosion(grid->cells[y][x].bombe)) {

                Position p;
                int portee;

                p.x = x;
                p.y = y;

                portee =
                    grid->cells[y][x].bombe.niv_explosion.taille_explosion;

                if (grid->cells[y][x].bombe.type == BOMBE_TYPE_PUISSANTE)

                    explosion_puissante(grid, j, p, portee);

                else if (grid->cells[y][x].bombe.type == BOMBE_TYPE_CARREE)

                    explosion_carre(grid, j, p, portee);

                else

                    explosion(grid, j, p);

                grid->cells[y][x].bombe.etat = BOMBE_INACTIVE;

                if (grid->cells[y][x].bombe.joueur_id == j->id &&
                    j->nb_bombe_active > 0)

                    j->nb_bombe_active--;
            }
        }
    }

    /* Verification de la mort du joueur */
    if (j->p.x >= 0 && j->p.x < grid->width &&
        j->p.y >= 0 && j->p.y < grid->height &&
        grid->cells[j->p.y][j->p.x].explosion_timer > 0)

        j->etat = JOUEUR_MORT;
}
