#include "../include/gestion_bombe.h"
#include "../include/gestion_bombe_special.h"
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/ajout_bonus.h"
#include <time.h>

/**
 * @file gestion_bombe.c
 * @brief Pose des bombes et calcul des explosions.
 */

/** @brief Duree d'affichage d'une explosion, exprimee en images/Frames. */
#define EXPLOSION_DURATION_FRAMES 12

/** @brief Verifie les conditions de pose d'une bombe sur la case cible.
 *  @param grid Grille consultee.
 *  @param j Joueur qui souhaite poser la bombe.
 *  @param p Case cible.
 *  @return 1 si la case est disponible et que le joueur a une bombe, 0 sinon.
 */
int verif_pose_bombe(const Grid *grid, const Joueur *j, Position p){
    int valide = 0;

    if (p.x >= 0 && p.x < grid->width && p.y >= 0 && p.y < grid->height){
        if (j->nb_bombe_active < j->nb_bombe_max && grid->cells[p.y][p.x].bombe.etat == BOMBE_INACTIVE && grid->cells[p.y][p.x].terrain == TERRAIN_EMPTY){
            valide = 1;
        }
    }

    return valide;
}

/** @brief Initialise une bombe du type demande, si elle est disponible.
 *  @param grid Grille modifiee.
 *  @param j Joueur dont les compteurs sont mis a jour.
 *  @param p Position de pose.
 *  @param type Type de bombe a poser.
 */
static void poser_bombe_type(Grid *grid, Joueur *j, Position p, BombeType type){
    int disponible = verif_pose_bombe(grid, j, p);

    if (type == BOMBE_TYPE_PUISSANTE && j->nb_special_destruction <= 0)
        disponible = 0;

    if (type == BOMBE_TYPE_CARREE && j->nb_special_square <= 0)
        disponible = 0;

    if (disponible) {

        grid->cells[p.y][p.x].bombe.etat = BOMBE_ACTIVE;
        grid->cells[p.y][p.x].bombe.joueur_id = j->id;
        grid->cells[p.y][p.x].bombe.heure_placement = time(NULL);
        grid->cells[p.y][p.x].bombe.type = type;
        grid->cells[p.y][p.x].bombe.touche = BOMBE_NON_TOUCHE;
        grid->cells[p.y][p.x].bombe.niv_explosion = j->explosion;

        if (type == BOMBE_TYPE_CARREE) {
            grid->cells[p.y][p.x].bombe.niv_explosion.taille_explosion = j->rayon_bombe_carre;
        }

        j->nb_bombe_active++;

        if (type == BOMBE_TYPE_PUISSANTE){
            j->nb_special_destruction--;
        }
        else if (type == BOMBE_TYPE_CARREE){
            j->nb_special_square--;
        }
    }
}

/** @brief Pose une bombe normale.
 *  @param grid Grille modifiee.
 *  @param j Joueur proprietaire de la bombe.
 *  @param p Position de pose.
 */
void poser_bombe(Grid *grid, Joueur *j, Position p){
    poser_bombe_type(grid, j, p, BOMBE_TYPE_NORMALE);
}

/** @brief Pose une bombe puissante.
 *  @param grid Grille modifiee.
 *  @param j Joueur proprietaire de la bombe.
 *  @param p Position de pose.
 */
void poser_bombe_puissante(Grid *grid, Joueur *j, Position p){
    poser_bombe_type(grid, j, p, BOMBE_TYPE_PUISSANTE);
}

/** @brief Pose une bombe a explosion carree.
 *  @param grid Grille modifiee.
 *  @param j Joueur proprietaire de la bombe.
 *  @param p Position de pose.
 */
void poser_bombe_carre(Grid *grid, Joueur *j, Position p){
    poser_bombe_type(grid, j, p, BOMBE_TYPE_CARREE);
}

/** @brief Determine si la fusee est ecoulee ou si la bombe a ete touchee.
 *  @param b Bombe a examiner.
 *  @return 1 si une explosion doit etre declenchee, 0 sinon.
 */
int verif_explosion(Bombe b){
    return b.touche == BOMBE_TOUCHE || difftime(time(NULL), b.heure_placement) >= BOMB_FUSE_SECONDS;
}

/** @brief Calcule le terrain resultant d'une explosion standard.
 *  @param terrain Terrain avant l'explosion.
 *  @return Terrain apres l'explosion.
 */
TerrainType result_explosion(TerrainType terrain){
    TerrainType resultat = terrain;

    switch (terrain){

    case TERRAIN_WALL_REINFORCED:
        resultat = TERRAIN_WALL_CRACKED;
        break;

    case TERRAIN_WALL_INDESTRUCTIBLE:
        resultat = TERRAIN_WALL_INDESTRUCTIBLE;
        break;

    case TERRAIN_WALL_EXPLOSIVE:
        resultat = TERRAIN_EMPTY;
        break;
    
    case TERRAIN_WALL_CRACKED:
        resultat = TERRAIN_EMPTY;
        break;
    
    case TERRAIN_EMPTY:
        resultat = TERRAIN_EMPTY;
        break;

    case TERRAIN_RUBBLE:
        resultat = TERRAIN_RUBBLE;
        break;
    }
    return resultat;
}

static void explosion_direction_portee(Grid *grid, Joueur *j, Position p, short sens, int portee);

/** @brief Propage une explosion sur les quatre axes.
 *  @param grid Grille modifiee.
 *  @param j Joueur auquel attribuer les destructions.
 *  @param p Centre de l'explosion.
 *  @param portee Portee en cases.
 */
static void explosion_portee(Grid *grid, Joueur *j, Position p, int portee){
    short sens;
    for (sens = 1; sens <= 4; sens++){
        explosion_direction_portee(grid, j, p, sens, portee);
    }
}
/** @brief Propage une branche d'explosion dans une direction.
 *  @param grid Grille modifiee.
 *  @param j Joueur auquel attribuer les destructions.
 *  @param p Centre de l'explosion.
 *  @param sens Direction numerotee de 1 a 4.
 *  @param portee Nombre maximal de cases a parcourir.
 */
static void explosion_direction_portee(Grid *grid, Joueur *j, Position p, short sens, int portee){
    int direction_x = 0, direction_y = 0, i, x, y, continuer = 1;

    switch (sens) {

    case 1:
        direction_x = -1;
        break;

    case 2:
        direction_x = 1;
        break;

    case 3:
        direction_y = 1;
        break;

    case 4:
        direction_y = -1;
        break;

    default:
        continuer = 0;
    }

    for (i = 0; i <= portee && continuer; i++) {

        x = p.x + direction_x * i;
        y = p.y + direction_y * i;

        if (x < 0 || x >= grid->width || y < 0 || y >= grid->height){
            continuer = 0;

        } 
        else if (grid->cells[y][x].terrain == TERRAIN_WALL_INDESTRUCTIBLE){
            continuer = 0;
        } 
        else {
            grid->cells[y][x].explosion_timer = EXPLOSION_DURATION_FRAMES;

            if (grid->cells[y][x].bombe.etat == BOMBE_ACTIVE){
                grid->cells[y][x].bombe.touche = BOMBE_TOUCHE;
            }

            if (grid->cells[y][x].terrain == TERRAIN_WALL_EXPLOSIVE){
                Position centre;
                
                grid->cells[y][x].terrain = TERRAIN_EMPTY;
                j->score += 100;

                centre.x = x;
                centre.y = y;

                explosion_mur(grid, j, centre);

                continuer = 0;

            } 
            else if (grid->cells[y][x].terrain != TERRAIN_EMPTY && grid->cells[y][x].terrain != TERRAIN_RUBBLE){

                TerrainType terrain = grid->cells[y][x].terrain;

                grid->cells[y][x].terrain = result_explosion(terrain);

                if (terrain == TERRAIN_WALL_CRACKED){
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

/** @brief Propage une explosion dans une seule direction.
 *  @param grid Grille modifiee.
 *  @param j Joueur concerne.
 *  @param p Position de la bombe.
 *  @param sens Direction numerotee de 1 a 4.
 */
void explosion_direction(Grid *grid, Joueur *j, Position p, short sens){
    int portee;

    if (p.x >= 0 && p.x < grid->width && p.y >= 0 && p.y < grid->height){

        portee = grid->cells[p.y][p.x].bombe.niv_explosion.taille_explosion;

        explosion_direction_portee(grid, j, p, sens, portee);
    }
}

/** @brief Declenche une explosion normale dans les quatre directions.
 *  @param grid Grille modifiee.
 *  @param j Joueur auquel attribuer les destructions.
 *  @param p Position de la bombe.
 */
void explosion(Grid *grid, Joueur *j, Position p){
    int portee;

    if (p.x >= 0 && p.x < grid->width && p.y >= 0 && p.y < grid->height){

        portee = grid->cells[p.y][p.x].bombe.niv_explosion.taille_explosion;

        explosion_portee(grid, j, p, portee);
    }
}

/** @brief Met a jour les explosions actives puis declenche les bombes dues.
 *  @param grid Grille dont les bombes et explosions sont mises a jour.
 *  @param j Joueur dont l'etat et les compteurs peuvent changer.
 */
void gerer_bombes(Grid *grid, Joueur *j){
    int x, y;

    /* Gestion des durees d'explosion */
    for (y = 0; y < grid->height; y++){
        for (x = 0; x < grid->width; x++){

            if (grid->cells[y][x].explosion_timer > 0){
                grid->cells[y][x].explosion_timer--;
            }
        }
    }

    /* Gestion des explosions */
    for (y = 0; y < grid->height; y++) {
        for (x = 0; x < grid->width; x++) {

            if (grid->cells[y][x].bombe.etat == BOMBE_ACTIVE && verif_explosion(grid->cells[y][x].bombe)){

                Position p;
                int portee;

                p.x = x;
                p.y = y;

                portee = grid->cells[y][x].bombe.niv_explosion.taille_explosion;

                if (grid->cells[y][x].bombe.type == BOMBE_TYPE_PUISSANTE){
                    explosion_puissante(grid, j, p, portee);
                }

                else if (grid->cells[y][x].bombe.type == BOMBE_TYPE_CARREE){
                    explosion_carre(grid, j, p, portee);
                }
                else{
                    explosion(grid, j, p);
                }
                grid->cells[y][x].bombe.etat = BOMBE_INACTIVE;

                if (grid->cells[y][x].bombe.joueur_id == j->id && j->nb_bombe_active > 0){
                    j->nb_bombe_active--;
                }
            }
        }
    }

    /* Verification de la mort du joueur */
    if (j->p.x >= 0 && j->p.x < grid->width && j->p.y >= 0 && j->p.y < grid->height && grid->cells[j->p.y][j->p.x].explosion_timer > 0){
        j->etat = JOUEUR_MORT;
    }
}

void explosion_mur(Grid *grid, Joueur *j, Position p) {
    explosion_portee(grid, j, p, 1);
}