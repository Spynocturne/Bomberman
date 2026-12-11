#include <stdio.h>
#include <string.h>
#include <time.h>

#include "../include/sauvegarde.h"

/**
 * @file sauvegarde.c
 * @brief Lecture et ecriture des fichiers de sauvegarde.
 */

/**
 * @brief Ouvre le fichier associe a un emplacement.
 */
FILE *ouvrir_fichier_sauvegarde(int emplacement, char *mode)
{
    FILE *fichier = NULL;

    if (emplacement == 1) {
        fichier = fopen(FICHIER_SAUVEGARDE_1, mode);
    }

    if (emplacement == 2) {
        fichier = fopen(FICHIER_SAUVEGARDE_2, mode);
    }

    if (emplacement == 3) {
        fichier = fopen(FICHIER_SAUVEGARDE_3, mode);
    }

    if (emplacement == 4) {
        fichier = fopen(FICHIER_SAUVEGARDE_4, mode);
    }

    return fichier;
}


/**
 * @brief Sauvegarde la grille et le joueur.
 */
int sauvegarder_partie(Grid *grille, Joueur *joueur, int emplacement)
{
    FILE *fichier = NULL;

    int ligne;
    int col;
    int resultat = 1;

    if (grille == NULL || joueur == NULL) {
        resultat = 0;
    }

    if (resultat == 1) {
        if (emplacement < 1 || emplacement > NB_SAUVEGARDES) {
            resultat = 0;
        }
    }

    if (resultat == 1) {
        if (grille->width <= 0 ||
            grille->width > MAX_GRID_WIDTH ||
            grille->height <= 0 ||
            grille->height > MAX_GRID_HEIGHT) {
            resultat = 0;
        }
    }

    if (resultat == 1) {
        fichier = ouvrir_fichier_sauvegarde(emplacement, "w");

        if (fichier == NULL) {
            resultat = 0;
        }
    }

    /* Signature et version */
    if (resultat == 1) {
        if (fprintf(fichier, "BOMBERMAN\n2\n") < 0) {
            resultat = 0;
        }
    }

    /* Date de sauvegarde */
    if (resultat == 1) {
        if (fprintf(fichier, "%ld\n", (long)time(NULL)) < 0) {
            resultat = 0;
        }
    }

    /* Dimensions de la grille */
    if (resultat == 1) {
        if (fprintf(fichier, "%d %d %d\n",
                    grille->width,
                    grille->height,
                    grille->has_borders) < 0) {
            resultat = 0;
        }
    }

    /* Informations du joueur */
    if (resultat == 1) {
        if (fprintf(fichier,
                    "%hd %d %d %hd %hd %hd %hd %hd %hd %d\n",
                    joueur->id,
                    joueur->p.x,
                    joueur->p.y,
                    joueur->nb_bombe_active,
                    joueur->nb_bombe_max,
                    joueur->nb_special_destruction,
                    joueur->nb_special_square,
                    joueur->explosion.taille_explosion,
                    joueur->rayon_bombe_carre,
                    (int)joueur->etat) < 0) {
            resultat = 0;
        }
    }

    /* Informations de chaque case */
    for (ligne = 0; resultat == 1 && ligne < grille->height; ligne++) {

        for (col = 0; resultat == 1 && col < grille->width; col++) {

            if (fprintf(fichier, "%d %d %d %d\n",
                        (int)grille->cells[ligne][col].terrain,
                        (int)grille->cells[ligne][col].bonus,
                        grille->cells[ligne][col].joueur_id,
                        grille->cells[ligne][col].explosion_timer) < 0) {
                resultat = 0;
            }

            /* Informations de la bombe */
            if (resultat == 1) {
                if (fprintf(fichier, "%hd %ld %d %d %hd %d\n",
                    grille->cells[ligne][col].bombe.joueur_id,
                    (long)grille->cells[ligne][col].bombe.heure_placement,
                    (int)grille->cells[ligne][col].bombe.etat,
                    (int)grille->cells[ligne][col].bombe.type,
                    grille->cells[ligne][col].bombe.niv_explosion.taille_explosion,
                    (int)grille->cells[ligne][col].bombe.touche) < 0) {
                    resultat = 0;
                }
            }
        }
    }

    /* Fermeture du fichier */
    if (fichier != NULL) {
        if (fclose(fichier) != 0) {
            resultat = 0;
        }
    }

    return resultat;
}


/**
 * @brief Charge une sauvegarde et restaure la partie.
 */
int charger_partie(Grid *grille, Joueur *joueur, int emplacement)
{
    FILE *fichier = NULL;

    Grid nouvelle_grille;
    Joueur nouveau_joueur;

    int ligne;
    int col;

    int resultat = 1;

    int version;
    int largeur;
    int hauteur;
    int bordures;

    int terrain;
    int bonus;
    int joueur_id;
    int explosion_timer;

    int etat_joueur;
    int etat_bombe;
    int type_bombe;
    int touche_bombe;

    short id_bombe;
    short taille_bombe;

    long date_sauvegarde;
    long heure_bombe;
    long decalage;

    char signature[20];

    /* Verification des parametres */
    if (grille == NULL || joueur == NULL) {
        resultat = 0;
    }

    if (resultat == 1) {
        if (emplacement < 1 || emplacement > NB_SAUVEGARDES) {
            resultat = 0;
        }
    }

    /* Ouverture du fichier */
    if (resultat == 1) {
        fichier = ouvrir_fichier_sauvegarde(emplacement, "r");

        if (fichier == NULL) {
            resultat = 0;
        }
    }

    /* Lecture de la signature */
    if (resultat == 1) {
        if (fscanf(fichier, "%19s", signature) != 1 ||
            strcmp(signature, "BOMBERMAN") != 0) {
            resultat = 0;
        }
    }

    /* Lecture de la version */
    if (resultat == 1) {
        if (fscanf(fichier, "%d", &version) != 1 ||
            (version != 1 && version != 2)) {
            resultat = 0;
        }
    }

    /* Lecture de la date */
    if (resultat == 1) {
        if (fscanf(fichier, "%ld", &date_sauvegarde) != 1) {
            resultat = 0;
        }
    }

    /* Lecture des dimensions */
    if (resultat == 1) {
        if (fscanf(fichier, "%d %d %d",
                   &largeur, &hauteur, &bordures) != 3) {
            resultat = 0;
        }
    }

    if (resultat == 1) {
        if (largeur <= 0 || largeur > MAX_GRID_WIDTH ||
            hauteur <= 0 || hauteur > MAX_GRID_HEIGHT ||
            (bordures != 0 && bordures != 1)) {
            resultat = 0;
        }
    }

    /* Initialisation de la nouvelle grille */
    if (resultat == 1) {
        clear_grid(&nouvelle_grille);

        nouvelle_grille.width = largeur;
        nouvelle_grille.height = hauteur;
        nouvelle_grille.has_borders = bordures;
    }

    /* Lecture des informations du joueur */
    if (resultat == 1) {

        if (version == 2) {

            if (fscanf(fichier, "%hd %d %d %hd %hd %hd %hd %hd %hd %d",
                       &nouveau_joueur.id,
                       &nouveau_joueur.p.x,
                       &nouveau_joueur.p.y,
                       &nouveau_joueur.nb_bombe_active,
                       &nouveau_joueur.nb_bombe_max,
                       &nouveau_joueur.nb_special_destruction,
                       &nouveau_joueur.nb_special_square,
                       &nouveau_joueur.explosion.taille_explosion,
                       &nouveau_joueur.rayon_bombe_carre,
                       &etat_joueur) != 10) {
                resultat = 0;
            }

        } else {

            /* Ancienne sauvegarde version 1 */
            if (fscanf(fichier, "%hd %d %d %hd %hd %hd %hd %hd %d",
                       &nouveau_joueur.id,
                       &nouveau_joueur.p.x,
                       &nouveau_joueur.p.y,
                       &nouveau_joueur.nb_bombe_active,
                       &nouveau_joueur.nb_bombe_max,
                       &nouveau_joueur.nb_special_destruction,
                       &nouveau_joueur.nb_special_square,
                       &nouveau_joueur.explosion.taille_explosion,
                       &etat_joueur) != 9) {
                resultat = 0;
            }

            nouveau_joueur.rayon_bombe_carre =
                RAYON_BOMBE_CARRE_INITIAL;
        }
    }

    /* Verification du rayon de la bombe carree */
    if (resultat == 1) {

        if (nouveau_joueur.rayon_bombe_carre <
                RAYON_BOMBE_CARRE_INITIAL ||
            nouveau_joueur.rayon_bombe_carre >
                MAX_RAYON_BOMBE_CARRE) {

            nouveau_joueur.rayon_bombe_carre =
                RAYON_BOMBE_CARRE_INITIAL;
        }
    }

    /* Verification de l'etat du joueur */
    if (resultat == 1) {
        if (etat_joueur < JOUEUR_MORT ||
            etat_joueur > JOUEUR_VIVANT) {
            resultat = 0;
        }
    }

    /* Verification de la position du joueur */
    if (resultat == 1) {
        if (nouveau_joueur.p.x < 0 ||
            nouveau_joueur.p.x >= largeur ||
            nouveau_joueur.p.y < 0 ||
            nouveau_joueur.p.y >= hauteur) {
            resultat = 0;
        }
    }

    if (resultat == 1) {
        nouveau_joueur.etat = (JoueurEtat)etat_joueur;
    }

    /* Lecture de toutes les cases */
    for (ligne = 0; resultat == 1 && ligne < hauteur; ligne++) {

        for (col = 0; resultat == 1 && col < largeur; col++) {

            /* Lecture du terrain et du bonus */
            if (fscanf(fichier, "%d %d %d %d",
                       &terrain,
                       &bonus,
                       &joueur_id,
                       &explosion_timer) != 4) {
                resultat = 0;
            }

            if (resultat == 1) {

                if (terrain < TERRAIN_EMPTY ||
                    terrain > TERRAIN_RUBBLE ||
                    bonus < BONUS_NONE ||
                    bonus > BONUS_SPECIAL_SQUARE) {
                    resultat = 0;
                }
            }

            if (resultat == 1) {

                nouvelle_grille.cells[ligne][col].terrain =
                    (TerrainType)terrain;

                nouvelle_grille.cells[ligne][col].bonus =
                    (BonusType)bonus;

                nouvelle_grille.cells[ligne][col].joueur_id =
                    joueur_id;

                nouvelle_grille.cells[ligne][col].explosion_timer =
                    explosion_timer;
            }

            /* Lecture de la bombe */
            if (resultat == 1) {

                if (fscanf(fichier, "%hd %ld %d %d %hd %d",
                           &id_bombe,
                           &heure_bombe,
                           &etat_bombe,
                           &type_bombe,
                           &taille_bombe,
                           &touche_bombe) != 6) {
                    resultat = 0;
                }
            }

            if (resultat == 1) {

                if (etat_bombe < BOMBE_INACTIVE ||
                    etat_bombe > BOMBE_ACTIVE ||
                    type_bombe < BOMBE_TYPE_NORMALE ||
                    type_bombe > BOMBE_TYPE_CARREE ||
                    touche_bombe < BOMBE_NON_TOUCHE ||
                    touche_bombe > BOMBE_TOUCHE) {
                    resultat = 0;
                }
            }

            if (resultat == 1) {

                nouvelle_grille.cells[ligne][col].bombe.joueur_id =
                    id_bombe;

                nouvelle_grille.cells[ligne][col].bombe.heure_placement =
                    (time_t)heure_bombe;

                nouvelle_grille.cells[ligne][col].bombe.etat =
                    (BombeEtat)etat_bombe;

                nouvelle_grille.cells[ligne][col].bombe.type =
                    (BombeType)type_bombe;

                nouvelle_grille.cells[ligne][col].bombe.niv_explosion.taille_explosion =
                    taille_bombe;

                nouvelle_grille.cells[ligne][col].bombe.touche =
                    (BombeTouche)touche_bombe;
            }
        }
    }

    /* Fermeture du fichier */
    if (fichier != NULL) {
        if (fclose(fichier) != 0) {
            resultat = 0;
        }
    }

    /* Calcul du temps passe depuis la sauvegarde */
    if (resultat == 1) {

        decalage = (long)time(NULL) - date_sauvegarde;

        /* Reajustement des bombes actives */
        for (ligne = 0; ligne < hauteur; ligne++) {

            for (col = 0; col < largeur; col++) {

                if (nouvelle_grille.cells[ligne][col].bombe.etat ==
                    BOMBE_ACTIVE) {

                    nouvelle_grille.cells[ligne][col].bombe.heure_placement +=
                        (time_t)decalage;
                }
            }
        }

        /* Remplacement des anciennes donnees */
        *grille = nouvelle_grille;
        *joueur = nouveau_joueur;
    }

    return resultat;
}
