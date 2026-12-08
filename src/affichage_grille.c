#include <stdio.h>
#include <MLV/MLV_all.h>
#include "../include/grille.h"
#include "../include/affichage_grille.h"

/**
 * @file affichage_grille.c
 * @brief Implementation des fonctions d'affichage de la grille.
 */

/**
 * @brief Taille, en pixels, d'une case de la grille.
 *
 * Toutes les conversions entre coordonnees de grille et coordonnees d'ecran
 * utilisent cette constante.
 */
#define TAILLE_CASE 40

/**
 * @brief Charge les images du jeu et les adapte a la taille de la grille.
 *
 * Les images sont chargees depuis le dossier assets. La valeur TAILLE_CASE
 * determine leur largeur et leur hauteur apres redimensionnement. MLV retourne
 * un pointeur NULL lorsqu'une image ne peut pas etre chargee ; le code appelle
 * donc MLV_resize_image() uniquement lorsque le pointeur est valide.
 *
 * @param[out] assets Structure recevant les pointeurs vers les images chargees.
 *
 * @note Les images manquantes sont gerees comme des cases en couleur par les
 *       fonctions d'affichage.
 *
 * @see afficher_grille()
 * @see afficher_joueur()
 * @see liberer_assets_grille()
 */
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

    assets->bombe_puissante =
        MLV_load_image("assets/H_bombe_puissante.png");

    assets->bombe_carre =
        MLV_load_image("assets/H_bombe_carre.png");

    assets->bonus_bombes =
        MLV_load_image("assets/H_bonus_bombe.gif");

    assets->bonus_portee =
        MLV_load_image("assets/H_bonus_explosion.gif");

    assets->bonus_puissante =
        MLV_load_image("assets/H_bonus_bombe_puissante.gif");

    assets->bonus_carre =
        MLV_load_image("assets/H_bonus_bombe_carre.gif");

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

    if (assets->bombe_puissante != NULL)
        MLV_resize_image(assets->bombe_puissante,
                         TAILLE_CASE - 10, TAILLE_CASE - 10);

    if (assets->bombe_carre != NULL)
        MLV_resize_image(assets->bombe_carre,
                         TAILLE_CASE - 10, TAILLE_CASE - 10);

    if (assets->bonus_bombes != NULL)
        MLV_resize_image(assets->bonus_bombes, TAILLE_CASE / 2, TAILLE_CASE / 2);

    if (assets->bonus_portee != NULL)
        MLV_resize_image(assets->bonus_portee, TAILLE_CASE / 2, TAILLE_CASE / 2);

    if (assets->bonus_puissante != NULL)
        MLV_resize_image(assets->bonus_puissante,
                         TAILLE_CASE / 2, TAILLE_CASE / 2);

    if (assets->bonus_carre != NULL)
        MLV_resize_image(assets->bonus_carre, TAILLE_CASE / 2, TAILLE_CASE / 2);
}

/**
 * @brief Affiche le contenu actuel de la grille.
 *
 * Parcours:
 * - chaque case est dessinee a partir de son terrain ;
 * - un bonus eventuel est dessine au-dessus du terrain ;
 * - une explosion active et une bombe active sont ajoutees dans cet ordre ;
 * - un contour noir delimite enfin chaque case.
 *
 * @param grille Etat de la grille, lu ligne par ligne puis colonne par colonne.
 * @param assets Images disponibles pour dessiner les terrains et les objets.
 *
 * @colonne * TAILnote Une case est positionnee a (LE_CASE, ligne * TAILLE_CASE).
 * @warning La fonction suppose que grille.cells est initialise avec les bonnes
 *          dimensions de largeur et hauteur.
 */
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

            if (grille.cells[ligne][col].bonus == BONUS_MORE_BOMBS &&
                assets.bonus_bombes != NULL) {
                MLV_draw_image(
                    assets.bonus_bombes,
                    col * TAILLE_CASE + TAILLE_CASE / 4,
                    ligne * TAILLE_CASE + TAILLE_CASE / 4
                );
            } else if (grille.cells[ligne][col].bonus == BONUS_MORE_EXPLOSION &&
                       assets.bonus_portee != NULL) {
                MLV_draw_image(
                    assets.bonus_portee,
                    col * TAILLE_CASE + TAILLE_CASE / 4,
                    ligne * TAILLE_CASE + TAILLE_CASE / 4
                );
            } else if (grille.cells[ligne][col].bonus ==
                           BONUS_SPECIAL_DESTRUCTION &&
                       assets.bonus_puissante != NULL) {
                MLV_draw_image(
                    assets.bonus_puissante,
                    col * TAILLE_CASE + TAILLE_CASE / 4,
                    ligne * TAILLE_CASE + TAILLE_CASE / 4
                );
            } else if (grille.cells[ligne][col].bonus ==
                           BONUS_SPECIAL_SQUARE &&
                       assets.bonus_carre != NULL) {
                MLV_draw_image(
                    assets.bonus_carre,
                    col * TAILLE_CASE + TAILLE_CASE / 4,
                    ligne * TAILLE_CASE + TAILLE_CASE / 4
                );
            } else if (grille.cells[ligne][col].bonus != BONUS_NONE) {
                MLV_draw_filled_rectangle(
                    col * TAILLE_CASE + TAILLE_CASE / 4,
                    ligne * TAILLE_CASE + TAILLE_CASE / 4,
                    TAILLE_CASE / 2,
                    TAILLE_CASE / 2,
                    MLV_COLOR_GOLD
                );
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
                if (grille.cells[ligne][col].bombe.type ==
                        BOMBE_TYPE_PUISSANTE &&
                    assets.bombe_puissante != NULL) {
                    MLV_draw_image(
                        assets.bombe_puissante,
                        col * TAILLE_CASE + 5,
                        ligne * TAILLE_CASE + 5
                    );
                } else if (grille.cells[ligne][col].bombe.type ==
                               BOMBE_TYPE_CARREE &&
                           assets.bombe_carre != NULL) {
                    MLV_draw_image(
                        assets.bombe_carre,
                        col * TAILLE_CASE + 5,
                        ligne * TAILLE_CASE + 5
                    );
                } else if (grille.cells[ligne][col].bombe.type ==
                               BOMBE_TYPE_NORMALE &&
                           assets.bombe != NULL) {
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

/**
 * @brief Dessine un joueur a sa position dans la grille.
 *
 * Les coordonnees j.p.x et j.p.y representent des positions de cases. Elles
 * sont multipliees par TAILLE_CASE pour obtenir la position en pixels.
 *
 * @param j Joueur a afficher.
 * @param assets Ressources graphiques ; personnage doit etre l'image du joueur.
 *
 * @note Si assets.personnage vaut NULL, un rectangle rouge est dessine.
 */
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

/**
 * @brief Libere les ressources graphiques chargees pour la grille.
 *
 * Cette fonction verifie chaque pointeur avant d'appeler MLV_free_image().
 * Apres la liberation, tous les champs sont remis a NULL pour garantir que
 * la structure ne conserve pas de pointeurs vers des objets detruits.
 *
 * @param[in,out] assets Structure dont les images doivent etre liberees.
 *
 * @warning Ne pas appeler cette fonction deux fois avec la meme structure sans
 *          avoir recharge les images, car les pointeurs sont remis a NULL.
 */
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

    if (assets->bombe_puissante != NULL)
        MLV_free_image(assets->bombe_puissante);

    if (assets->bombe_carre != NULL)
        MLV_free_image(assets->bombe_carre);

    if (assets->bonus_bombes != NULL)
        MLV_free_image(assets->bonus_bombes);

    if (assets->bonus_portee != NULL)
        MLV_free_image(assets->bonus_portee);

    if (assets->bonus_puissante != NULL)
        MLV_free_image(assets->bonus_puissante);

    if (assets->bonus_carre != NULL)
        MLV_free_image(assets->bonus_carre);

    assets->mur_indestructible = NULL;
    assets->mur_destructible = NULL;
    assets->sol = NULL;
    assets->personnage = NULL;
    assets->bombe = NULL;
    assets->mur_renforce = NULL;
    assets->debris = NULL;
    assets->explosion = NULL;
    assets->bombe_puissante = NULL;
    assets->bombe_carre = NULL;
    assets->bonus_bombes = NULL;
    assets->bonus_portee = NULL;
    assets->bonus_puissante = NULL;
    assets->bonus_carre = NULL;
}
