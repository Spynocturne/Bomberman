#include <stdio.h>
#include <MLV/MLV_all.h>
#include "../include/grille.h"
#include "../include/affichage_grille.h"
#define TAILLE_CASE 40

void charger_assets_grille(Assets_Grille *assets) {
    
    assets->mur_indestructible =
        MLV_load_image("assets/H_bloc_indestructible.png");

    assets->mur_destructible =
        MLV_load_image("assets/H_bloc_destructible.png");

    assets->sol =
        MLV_load_image("assets/H_bloc_sol.png");

    assets->personnage =
        MLV_load_image("assets/Personnage.png");

    assets->bombe =
        MLV_load_image("assets/H_bombe.png");

    assets->mur_renforce =
        MLV_load_image("assets/H_bloc_renforcee.png");

    assets->debris =
        MLV_load_image("assets/H_bloc_debris.png");

    assets->explosion =
        MLV_load_image("assets/H_explosion.gif");

    if (assets->mur_indestructible != NULL)
        MLV_resize_image(assets->mur_indestructible, TAILLE_CASE, TAILLE_CASE);

    if (assets->mur_destructible != NULL)
        MLV_resize_image(assets->mur_destructible, TAILLE_CASE, TAILLE_CASE);

    if (assets->sol != NULL)
        MLV_resize_image(assets->sol, TAILLE_CASE, TAILLE_CASE);

    if (assets->personnage != NULL)
        MLV_resize_image(assets->personnage, TAILLE_CASE, TAILLE_CASE);

    if (assets->bombe != NULL)
        MLV_resize_image(assets->bombe, TAILLE_CASE - 10, TAILLE_CASE - 10);

    if (assets->mur_renforce != NULL)
        MLV_resize_image(assets->mur_renforce, TAILLE_CASE, TAILLE_CASE);

    if (assets->debris != NULL)
        MLV_resize_image(assets->debris, TAILLE_CASE, TAILLE_CASE);

    if (assets->explosion != NULL)
        MLV_resize_image(assets->explosion, TAILLE_CASE - 10, TAILLE_CASE - 10);
}

void afficher_grille(Grid grille, Assets_Grille assets) {
    int ligne, col;

    for (ligne = 0; ligne < grille.height; ligne++) {
        for (col = 0; col < grille.width; col++) {

            switch (grille.cells[ligne][col].terrain) {

                case TERRAIN_EMPTY:
                    if (assets.sol != NULL) {
                        MLV_draw_image(
                            assets.sol,
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE
                         );
                    }
                    else {
                            /* Couleur par defaut */
                        MLV_draw_filled_rectangle(
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE,
                            TAILLE_CASE,
                            TAILLE_CASE,
                            MLV_COLOR_FIREBRICK
                        );
                    }
                    break;

                case TERRAIN_WALL_INDESTRUCTIBLE:

                    if (assets.mur_indestructible != NULL) {
                        MLV_draw_image(
                            assets.mur_indestructible,
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE
                        );
                    }
                    else {

                        /* Couleur par defaut */
                        MLV_draw_filled_rectangle(
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE,
                            TAILLE_CASE,
                            TAILLE_CASE,
                            MLV_COLOR_DARK_GRAY
                        );
                    }
                    break;

                case TERRAIN_WALL_CRACKED:

                    if (assets.mur_destructible != NULL) {
                        MLV_draw_image(
                            assets.mur_destructible,
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE
                        );
                    }
                    else {

                        /* Couleur par defaut */
                        MLV_draw_filled_rectangle(
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE,
                            TAILLE_CASE,
                            TAILLE_CASE,
                            MLV_COLOR_LIGHT_GRAY
                        );
                    }

                    break;

                case TERRAIN_WALL_REINFORCED:
                    if (assets.mur_renforce != NULL) {
                        MLV_draw_image(
                            assets.mur_renforce,
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE
                        );
                    } else {
                        MLV_draw_filled_rectangle(
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE,
                            TAILLE_CASE,
                            TAILLE_CASE,
                            MLV_COLOR_BLACK
                        );
                    }
                    break;

                case TERRAIN_WALL_EXPLOSIVE:
                    MLV_draw_filled_rectangle(
                        col * TAILLE_CASE,
                        ligne * TAILLE_CASE,
                        TAILLE_CASE,
                        TAILLE_CASE,
                        MLV_COLOR_RED
                    );
                    break;

                case TERRAIN_RUBBLE:
                    if (assets.debris != NULL) {
                        MLV_draw_image(
                            assets.debris,
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE
                        );
                    } else {
                        MLV_draw_filled_rectangle(
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE,
                            TAILLE_CASE,
                            TAILLE_CASE,
                            MLV_COLOR_GRAY
                        );
                    }
                    break;
            }

            if (grille.cells[ligne][col].explosion_timer > 0) {
                if (assets.explosion != NULL) {
                    MLV_draw_image(
                        assets.explosion,
                        col * TAILLE_CASE + 5,
                        ligne * TAILLE_CASE + 5
                    );
                } else {
                    MLV_draw_filled_rectangle(
                        col * TAILLE_CASE + 5,
                        ligne * TAILLE_CASE + 5,
                        TAILLE_CASE - 10,
                        TAILLE_CASE - 10,
                        MLV_COLOR_RED
                    );
                }
            }

            if (grille.cells[ligne][col].bombe.etat == BOMBE_ACTIVE) {
                if (assets.bombe != NULL) {
                    MLV_draw_image(
                        assets.bombe,
                        col * TAILLE_CASE + 5,
                        ligne * TAILLE_CASE + 5
                    );
                } else {
                    MLV_draw_filled_rectangle(
                        col * TAILLE_CASE + 10,
                        ligne * TAILLE_CASE + 10,
                        TAILLE_CASE - 20,
                        TAILLE_CASE - 20,
                        MLV_COLOR_BLACK
                    );
                }
            }

            /* Contour des cases */
            MLV_draw_rectangle(
                col * TAILLE_CASE,
                ligne * TAILLE_CASE,
                TAILLE_CASE,
                TAILLE_CASE,
                MLV_COLOR_BLACK
            );
        }
    }
}

void afficher_joueur(Joueur j, Assets_Grille assets) {

    if (assets.personnage != NULL) {

        MLV_draw_image(
            assets.personnage,
            j.p.x * TAILLE_CASE,
            j.p.y * TAILLE_CASE
        );

    }
    else {

        MLV_draw_filled_rectangle(
            j.p.x * TAILLE_CASE + 5,
            j.p.y * TAILLE_CASE + 5,
            TAILLE_CASE - 10,
            TAILLE_CASE - 10,
            MLV_COLOR_RED
        );
    }
}

void liberer_assets_grille(Assets_Grille *assets) {

    if (assets->mur_indestructible != NULL)
        MLV_free_image(assets->mur_indestructible);

    if (assets->mur_destructible != NULL)
        MLV_free_image(assets->mur_destructible);

    if (assets->sol != NULL)
        MLV_free_image(assets->sol);

    if (assets->personnage != NULL)
        MLV_free_image(assets->personnage);

    if (assets->bombe != NULL)
        MLV_free_image(assets->bombe);

    if (assets->mur_renforce != NULL)
        MLV_free_image(assets->mur_renforce);

    if (assets->debris != NULL)
        MLV_free_image(assets->debris);

    if (assets->explosion != NULL)
        MLV_free_image(assets->explosion);

    assets->mur_indestructible = NULL;
    assets->mur_destructible = NULL;
    assets->sol = NULL;
    assets->personnage = NULL;
    assets->bombe = NULL;
    assets->mur_renforce = NULL;
    assets->debris = NULL;
    assets->explosion = NULL;
}
