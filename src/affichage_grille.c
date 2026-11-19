
#include <stdio.h>
#include <MLV/MLV_all.h>
#include "../include/grille.h"
#include "../include/affichage_grille.h"

void afficher_grille(Grid grille) {
    int ligne, col;
    int taille_case = 40;

    for (ligne = 0; ligne < grille.height; ligne++) {
        for (col = 0; col < grille.width; col++) {

            switch (grille.cells[ligne][col].terrain) {

                case TERRAIN_EMPTY:
                    MLV_draw_filled_rectangle(
                        col * taille_case,
                        ligne * taille_case,
                        taille_case,
                        taille_case,
                        MLV_COLOR_FIREBRICK
                    );
                    break;

                case TERRAIN_WALL_INDESTRUCTIBLE:
                    MLV_draw_filled_rectangle(
                        col * taille_case,
                        ligne * taille_case,
                        taille_case,
                        taille_case,
                        MLV_COLOR_DARK_GRAY
                    );
                    break;

                case TERRAIN_WALL_CRACKED:
                    MLV_draw_filled_rectangle(
                        col * taille_case,
                        ligne * taille_case,
                        taille_case,
                        taille_case,
                        MLV_COLOR_LIGHT_GRAY
                    );
                    break;

                case TERRAIN_WALL_REINFORCED:
                    MLV_draw_filled_rectangle(
                        col * taille_case,
                        ligne * taille_case,
                        taille_case,
                        taille_case,
                        MLV_COLOR_BLACK
                    );
                    break;

                case TERRAIN_WALL_EXPLOSIVE:
                    MLV_draw_filled_rectangle(
                        col * taille_case,
                        ligne * taille_case,
                        taille_case,
                        taille_case,
                        MLV_COLOR_RED
                    );
                    break;

                case TERRAIN_RUBBLE:
                    MLV_draw_filled_rectangle(
                        col * taille_case,
                        ligne * taille_case,
                        taille_case,
                        taille_case,
                        MLV_COLOR_GRAY
                    );
                    break;
            }

            /* Contour des cases */
            MLV_draw_rectangle(
                col * taille_case,
                ligne * taille_case,
                taille_case,
                taille_case,
                MLV_COLOR_BLACK
            );
        }
    }
}
