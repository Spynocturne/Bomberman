#include <stdio.h>
#include <string.h>
#include <time.h>

#include "../include/sauvegarde.h"

/* Ouvrir le fichier correspondant a l'emplacement */
FILE *ouvrir_fichier_sauvegarde(int emplacement, char *mode)
{
    if (emplacement == 1) {
        return fopen(FICHIER_SAUVEGARDE_1, mode);
    }

    if (emplacement == 2) {
        return fopen(FICHIER_SAUVEGARDE_2, mode);
    }

    if (emplacement == 3) {
        return fopen(FICHIER_SAUVEGARDE_3, mode);
    }

    if (emplacement == 4) {
        return fopen(FICHIER_SAUVEGARDE_4, mode);
    }

    return NULL;
}


/* Sauvegarder une partie */
int sauvegarder_partie(Grid *grille, Joueur *joueur, int emplacement)
{
    FILE *fichier;
    int ligne;
    int col;
    int resultat;

    if (grille == NULL || joueur == NULL) {
        return 0;
    }

    if (emplacement < 1 || emplacement > NB_SAUVEGARDES) {
        return 0;
    }

    if (grille->width <= 0 ||
        grille->width > MAX_GRID_WIDTH ||
        grille->height <= 0 ||
        grille->height > MAX_GRID_HEIGHT) {
        return 0;
    }

    fichier = ouvrir_fichier_sauvegarde(emplacement, "w");

    if (fichier == NULL) {
        return 0;
    }

    resultat = 1;

    /* Signature et version */
    if (fprintf(fichier, "BOMBERMAN\n") < 0 ||
        fprintf(fichier, "1\n") < 0) {
        resultat = 0;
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
                    "%hd %d %d %hd %hd %hd %hd %hd %d\n",
                    joueur->id,
                    joueur->p.x,
                    joueur->p.y,
                    joueur->nb_bombe_active,
                    joueur->nb_bombe_max,
                    joueur->nb_special_destruction,
                    joueur->nb_special_square,
                    joueur->explosion.taille_explosion,
                    (int)joueur->etat) < 0) {
            resultat = 0;
        }
    }

    /* Informations de chaque case */
    for (ligne = 0; ligne < grille->height && resultat == 1; ligne++) {

        for (col = 0; col < grille->width && resultat == 1; col++) {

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
    if (fclose(fichier) != 0) {
        resultat = 0;
    }

    return resultat;
}


/* Charger une partie */
int charger_partie(Grid *grille, Joueur *joueur, int emplacement)
{
    FILE *fichier;

    Grid nouvelle_grille;
    Joueur nouveau_joueur;

    int ligne;
    int col;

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

    if (grille == NULL || joueur == NULL) {
        return 0;
    }

    if (emplacement < 1 || emplacement > NB_SAUVEGARDES) {
        return 0;
    }

    fichier = ouvrir_fichier_sauvegarde(emplacement, "r");

    if (fichier == NULL) {
        return 0;
    }

    /* Lecture de la signature */
    if (fscanf(fichier, "%19s", signature) != 1) {
        fclose(fichier);
        return 0;
    }

    if (strcmp(signature, "BOMBERMAN") != 0) {
        fclose(fichier);
        return 0;
    }

    /* Lecture de la version */
    if (fscanf(fichier, "%d", &version) != 1 || version != 1) {
        fclose(fichier);
        return 0;
    }

    /* Lecture de la date */
    if (fscanf(fichier, "%ld", &date_sauvegarde) != 1) {
        fclose(fichier);
        return 0;
    }

    /* Lecture des dimensions */
    if (fscanf(fichier, "%d %d %d",
               &largeur, &hauteur, &bordures) != 3) {
        fclose(fichier);
        return 0;
    }

    if (largeur <= 0 || largeur > MAX_GRID_WIDTH ||
        hauteur <= 0 || hauteur > MAX_GRID_HEIGHT ||
        (bordures != 0 && bordures != 1)) {
        fclose(fichier);
        return 0;
    }

    /* Initialisation de la nouvelle grille */
    clear_grid(&nouvelle_grille);

    nouvelle_grille.width = largeur;
    nouvelle_grille.height = hauteur;
    nouvelle_grille.has_borders = bordures;

    /* Lecture des informations du joueur */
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
        fclose(fichier);
        return 0;
    }

    if (etat_joueur < JOUEUR_MORT || etat_joueur > JOUEUR_VIVANT) {
        fclose(fichier);
        return 0;
    }

    if (nouveau_joueur.p.x < 0 ||
        nouveau_joueur.p.x >= largeur ||
        nouveau_joueur.p.y < 0 ||
        nouveau_joueur.p.y >= hauteur) {
        fclose(fichier);
        return 0;
    }

    nouveau_joueur.etat = (JoueurEtat)etat_joueur;

    /* Lecture de toutes les cases */
    for (ligne = 0; ligne < hauteur; ligne++) {

        for (col = 0; col < largeur; col++) {

            /* Lecture du terrain et du bonus */
            if (fscanf(fichier, "%d %d %d %d",
                       &terrain,
                       &bonus,
                       &joueur_id,
                       &explosion_timer) != 4) {
                fclose(fichier);
                return 0;
            }

            if (terrain < TERRAIN_EMPTY ||
                terrain > TERRAIN_RUBBLE ||
                bonus < BONUS_NONE ||
                bonus > BONUS_SPECIAL_SQUARE) {
                fclose(fichier);
                return 0;
            }

            nouvelle_grille.cells[ligne][col].terrain =
                (TerrainType)terrain;

            nouvelle_grille.cells[ligne][col].bonus =
                (BonusType)bonus;

            nouvelle_grille.cells[ligne][col].joueur_id = joueur_id;

            nouvelle_grille.cells[ligne][col].explosion_timer =
                explosion_timer;

            /* Lecture de la bombe */
            if (fscanf(fichier, "%hd %ld %d %d %hd %d",
                       &id_bombe,
                       &heure_bombe,
                       &etat_bombe,
                       &type_bombe,
                       &taille_bombe,
                       &touche_bombe) != 6) {
                fclose(fichier);
                return 0;
            }

            if (etat_bombe < BOMBE_INACTIVE ||
                etat_bombe > BOMBE_ACTIVE ||
                type_bombe < BOMBE_TYPE_NORMALE ||
                type_bombe > BOMBE_TYPE_CARREE ||
                touche_bombe < BOMBE_NON_TOUCHE ||
                touche_bombe > BOMBE_TOUCHE) {
                fclose(fichier);
                return 0;
            }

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

    /* Fermeture du fichier */
    if (fclose(fichier) != 0) {
        return 0;
    }

    /* Calcul du temps passe depuis la sauvegarde */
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

    return 1;
}
