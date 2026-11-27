#include <stdio.h>
#include <MLV/MLV_all.h>
#include "../include/grille.h"
#include "../include/affichage_grille.h"
#define TAILLE_CASE 40

/* charger les images */
MLV_Image *img_mur_indestructible = NULL;
MLV_Image *img_mur_destructible = NULL;

void charger_assets_grille() {

    img_mur_indestructible =
        MLV_load_image("../assets/bloc_indestructible.png");

    img_mur_destructible =
        MLV_load_image("../assets/H_bloc_destructible.png");

    /* Verifie si les images sont dans le bon repertoire et si = NULL alors on renvoie un message d'erreur */
    if (img_mur_indestructible == NULL) { 
        fprintf(stderr, "Erreur : impossible de charger bloc_indestructible.png\n");
    }

    if (img_mur_destructible == NULL) {
        fprintf(stderr, "Erreur : impossible de charger H_bloc_destructible.png\n");
    }

    /* Si tout est bon on redimensionne les assets */
    if (img_mur_indestructible != NULL) {
        MLV_resize_image(img_mur_indestructible,
                         TAILLE_CASE, TAILLE_CASE);
    }

    if (img_mur_destructible != NULL) {
        MLV_resize_image(img_mur_destructible,
                         TAILLE_CASE, TAILLE_CASE);
    }
}


void afficher_grille(Grid grille) {
    int ligne, col;

    for (ligne = 0; ligne < grille.height; ligne++) {
        for (col = 0; col < grille.width; col++) {

            switch (grille.cells[ligne][col].terrain) {

                case TERRAIN_EMPTY:
                    MLV_draw_filled_rectangle(
                        col * TAILLE_CASE,
                        ligne * TAILLE_CASE,
                        TAILLE_CASE,
                        TAILLE_CASE,
                        MLV_COLOR_FIREBRICK
                    );
                    break;

                case TERRAIN_WALL_INDESTRUCTIBLE:

                    if (img_mur_indestructible != NULL) {
                        MLV_draw_image(
                            img_mur_indestructible,
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE
                        );
                    }
                    else {

                        /* Couleur par défaut */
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

                    if (img_mur_destructible != NULL) {
                        MLV_draw_image(
                            img_mur_destructible,
                            col * TAILLE_CASE,
                            ligne * TAILLE_CASE
                        );
                    }
                    else {

                        /* Couleur par défaut */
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
                    MLV_draw_filled_rectangle(
                        col * TAILLE_CASE,
                        ligne * TAILLE_CASE,
                        TAILLE_CASE,
                        TAILLE_CASE,
                        MLV_COLOR_BLACK
                    );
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
                    MLV_draw_filled_rectangle(
                        col * TAILLE_CASE,
                        ligne * TAILLE_CASE,
                        TAILLE_CASE,
                        TAILLE_CASE,
                        MLV_COLOR_GRAY
                    );
                    break;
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

    void liberer_assets_grille(){
        if (img_mur_indestructible != NULL) {
        MLV_free_image(img_mur_indestructible);
        img_mur_indestructible = NULL;
    }

    if (img_mur_destructible != NULL) {
        MLV_free_image(img_mur_destructible);
        img_mur_destructible = NULL;
    }
}
