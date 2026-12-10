#include "../include/bombe.h"

/**
 * @file test_bombe.c
 * @brief Prototype historique de test de gestion des bombes.
 *
 * Ce fichier n'est pas inclus dans les cibles du Makefile principal.
 */

/*Fonctions :*/
/*
void initialiser_bombes(GestionBombes *gestion)           - Initialise toutes les bombes
void demander_bombe(GestionBombes *gestion, int x, int y) - Enregistre la position du joueur au moment de la demande
int trouver_bombe_libre(GestionBombes *gestion)           - Cherche une bombe disponible
void actualiser_bombes(GestionBombes *gestion,
CellType grille[MAX_GRID_HEIGHT][MAX_GRID_WIDTH])         - Actualise les bombes
                                                           
*/


/** @brief Initialise les emplacements de bombes de l'ancien prototype.
 *  @param gestion Etat de gestion des bombes a initialiser.
 */
void initialiser_bombes(GestionBombes *gestion)
{
    int i;

    gestion->demande_en_attente = 0;

    for (i = 0; i < MAX_BOMBS; i++) {
        gestion->bombes[i].active = 0;
    }
}


/** @brief Enregistre une demande de pose si aucune autre n'est en attente.
 *  @param gestion Etat de gestion des bombes.
 *  @param x Colonne de la demande.
 *  @param y Ligne de la demande.
 */
void demander_bombe(GestionBombes *gestion, int x, int y)
{
    if (gestion->demande_en_attente)
        return;

    gestion->demande_x = x;
    gestion->demande_y = y;
    gestion->demande_en_attente = 1;
}


/** @brief Recherche un emplacement libre parmi les bombes gerees.
 *  @param gestion Etat de gestion des bombes.
 *  @return Indice libre ou -1 si tous les emplacements sont occupes.
 */
static int trouver_bombe_libre(GestionBombes *gestion)
{
    int i;

    for (i = 0; i < MAX_BOMBS; i++) {
        if (!gestion->bombes[i].active)
            return i;
    }

    return -1;
}


/* Vérifie si la case de départ est devenue vide */
/** @brief Verifie si la case demandee est vide dans l'ancienne grille.
 *  @param gestion Etat contenant la position demandee.
 *  @param grille Tableau de cellules de l'ancien prototype.
 *  @return Valeur non nulle si la case est vide.
 */
static int peut_placer_bombe(
    GestionBombes *gestion,
    CellType grille[MAX_GRID_HEIGHT][MAX_GRID_WIDTH]
)
{
    int x = gestion->demande_x;
    int y = gestion->demande_y;

    return grille[y][x] == CELL_EMPTY;
}


/* Place une bombe dans la grille */
/** @brief Place une bombe dans l'ancien tableau de cellules.
 *  @param gestion Etat de gestion mis a jour.
 *  @param grille Tableau de cellules modifie.
 */
static void placer_bombe(
    GestionBombes *gestion,
    CellType grille[MAX_GRID_HEIGHT][MAX_GRID_WIDTH]
)
{
    int indice;
    int x = gestion->demande_x;
    int y = gestion->demande_y;

    indice = trouver_bombe_libre(gestion);

    if (indice == -1)
        return;

    grille[y][x] = CELL_BOMB;

    gestion->bombes[indice].x = x;
    gestion->bombes[indice].y = y;
    gestion->bombes[indice].heure_placement = time(NULL);
    gestion->bombes[indice].active = 1;

    gestion->demande_en_attente = 0;
}


/* Vérifie si le délai avant explosion est écoulé */
/** @brief Verifie si le delai avant explosion est ecoule.
 *  @param bombe Bombe a verifier.
 *  @return Valeur non nulle si le delai est atteint.
 */
static int verifier_explosion(Bombe *bombe)
{
    time_t maintenant = time(NULL);

    return difftime(maintenant, bombe->heure_placement)
           >= BOMB_FUSE_SECONDS;
}


/* Déclenche l'explosion d'une bombe */
/** @brief Retire une bombe expiree de l'ancienne grille.
 *  @param bombe Bombe a desactiver.
 *  @param grille Tableau de cellules modifie.
 */
static void exploser_bombe(
    Bombe *bombe,
    CellType grille[MAX_GRID_HEIGHT][MAX_GRID_WIDTH]
)
{
    int x = bombe->x;
    int y = bombe->y;

    printf("BOUM ! Bombe en (%d, %d)\n", x, y);

    if (grille[y][x] == CELL_BOMB) {
        grille[y][x] = CELL_EMPTY;
    }

    bombe->active = 0;
}


/* Vérifie toutes les bombes actives */
/** @brief Parcourt les bombes pour declencher celles qui ont expire.
 *  @param gestion Etat de gestion des bombes.
 *  @param grille Tableau de cellules modifie.
 */
static void verifier_toutes_les_bombes(
    GestionBombes *gestion,
    CellType grille[MAX_GRID_HEIGHT][MAX_GRID_WIDTH]
)
{
    int i;

    for (i = 0; i < MAX_BOMBS; i++) {

        if (gestion->bombes[i].active &&
            verifier_explosion(&gestion->bombes[i])) {

            exploser_bombe(&gestion->bombes[i], grille);
        }
    }
}


/* Fonction principale d'actualisation */
/** @brief Traite une demande de pose puis met a jour les bombes actives.
 *  @param gestion Etat de gestion des bombes.
 *  @param grille Tableau de cellules modifie.
 */
void actualiser_bombes(
    GestionBombes *gestion,
    CellType grille[MAX_GRID_HEIGHT][MAX_GRID_WIDTH]
)
{
    if (gestion->demande_en_attente &&
        peut_placer_bombe(gestion, grille)) {

        placer_bombe(gestion, grille);
    }

    verifier_toutes_les_bombes(gestion, grille);
}