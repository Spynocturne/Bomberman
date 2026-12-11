#include <stdio.h>
#include <time.h>
#include "../include/sauvegarde.h"

/**
 * @file sauvegarde.c
 * @brief Serialisation et restauration des parties depuis des fichiers texte.
 */

/**
 * @brief Enregistre la grille et le joueur dans un emplacement de sauvegarde.
 *
 * Ecrit la version 4 du format, la date de sauvegarde, les dimensions de la
 * grille, les caracteristiques du joueur et les donnees de chaque case.
 *
 * @param[in] grille Grille dont l'etat doit etre sauvegarde.
 * @param[in] joueur Joueur dont les caracteristiques doivent etre sauvegardees.
 * @param[in] emplacement Numero d'emplacement, compris entre 1 et NB_SAUVEGARDES.
 * @return 1 si l'ecriture et la fermeture du fichier reussissent, 0 sinon.
 *
 * @warning Le fichier de l'emplacement choisi est remplace s'il existe deja.
 */
int sauvegarder_partie(Grid *grille, Joueur *joueur, int emplacement){

    /* verifie que la grille, le joueur et l'emplacement sont valides */
    FILE *fichier = NULL;
    int ligne, col, valide = 1, heure_bombe, date_sauvegarde;

    if (grille == NULL || joueur == NULL){
        valide = 0;
    }
    if (emplacement < 1 || emplacement > NB_SAUVEGARDES){
        valide = 0;
    }
    if (valide && (grille->width <= 0 || grille->width > MAX_GRID_WIDTH || grille->height <= 0 || grille->height > MAX_GRID_HEIGHT)){
        valide = 0;
    }

    /* ouvre le fichier correspondant a l'emplacement qu'on a choisi */
    if (valide){
        if (emplacement == 1){
            fichier = fopen(FICHIER_SAUVEGARDE_1, "w");
        }
        if (emplacement == 2){
            fichier = fopen(FICHIER_SAUVEGARDE_2, "w");
        }
        if (emplacement == 3){
            fichier = fopen(FICHIER_SAUVEGARDE_3, "w");
        }
        if (emplacement == 4){
            fichier = fopen(FICHIER_SAUVEGARDE_4, "w");
        }
        if (fichier == NULL){
            valide = 0;
        }
    }

    /* enregistre la version de la sauvegarde */
    if (valide && fprintf(fichier, "4\n") < 0){
        valide = 0;
    }

    /* enregistre la date de la sauvegarde */
    if (valide){
        date_sauvegarde = time(NULL);
        if (fprintf(fichier, "%d\n", date_sauvegarde) < 0){
            valide = 0;
        }
    }

    /* enregistre la taille et les bordures de la grille */
    if (valide && fprintf(fichier, "%d %d %d\n", grille->width, grille->height, grille->has_borders) < 0)
        valide = 0;

    /* on enregistre chaque coordonne de chaque case */
    if (valide && fprintf(fichier, "%d %d %d %d %d %d %d %d %d %d\n",
        joueur->id, joueur->p.x, joueur->p.y, joueur->nb_bombe_active,
        joueur->nb_bombe_max, joueur->nb_special_destruction,
        joueur->nb_special_square, joueur->explosion.taille_explosion,
        joueur->etat, joueur->score) < 0)
        valide = 0;

    for (ligne = 0; valide && ligne < grille->height; ligne++) {
        for (col = 0; valide && col < grille->width; col++) {
            heure_bombe = grille->cells[ligne][col].bombe.heure_placement;

            if (fprintf(fichier, "%d %d %d %d %d %d %d %d %d %d\n",
                grille->cells[ligne][col].terrain,
                grille->cells[ligne][col].bonus,
                grille->cells[ligne][col].joueur_id,
                grille->cells[ligne][col].explosion_timer,
                grille->cells[ligne][col].bombe.joueur_id,
                heure_bombe,
                grille->cells[ligne][col].bombe.etat,
                grille->cells[ligne][col].bombe.type,
                grille->cells[ligne][col].bombe.niv_explosion.taille_explosion,
                grille->cells[ligne][col].bombe.touche) < 0) valide = 0;
        }
    }

    if (fichier != NULL && fclose(fichier) != 0)
        valide = 0;
    return valide;
}

/**
 * @brief Charge une sauvegarde dans la grille et le joueur fournis.
 *
 * Accepte les versions 1 a 4 du format. Les versions 2 et 3 contiennent une
 * ancienne valeur de portee propre aux bombes carrees, qui est ignoree ; la
 * version 4 utilise uniquement la portee d'explosion du joueur. Les champs
 * absents des anciennes versions sont completes avec des valeurs par defaut.
 * Les structures fournies ne sont mises a jour qu'apres la lecture complete
 * du fichier. Le temps ecoule depuis la sauvegarde est ajoute a l'heure de
 * pose des bombes actives pour suspendre leur compte a rebours pendant que la
 * partie n'est pas chargee.
 *
 * @param[out] grille Grille qui recevra l'etat restaure.
 * @param[out] joueur Joueur qui recevra les caracteristiques restaurees.
 * @param[in] emplacement Numero d'emplacement, compris entre 1 et NB_SAUVEGARDES.
 * @return 1 si la lecture et la fermeture du fichier reussissent, 0 si
 *         l'emplacement est invalide ou si une operation de lecture echoue.
 */
int charger_partie(Grid *grille, Joueur *joueur, int emplacement)
{
    FILE *fichier = NULL;
    Grid nouvelle_grille;
    Joueur nouveau_joueur;
    int ligne, col, valide = 1;
    int version, largeur, hauteur, bordures;
    int id, x, y, bombes_actives, bombes_max;
    int special_destruction, special_square, explosion, champ_obsolete;
    int score, etat_joueur;
    int terrain, bonus, joueur_id, explosion_timer;
    int id_bombe, heure_bombe, etat_bombe, type_bombe, taille_bombe, touche_bombe;
    int date_sauvegarde, decalage;

    /* verifie que la grille, le joueur et l'emplacement de la sauv sont valides */
    if (grille == NULL || joueur == NULL) valide = 0;
    if (emplacement < 1 || emplacement > NB_SAUVEGARDES)
        valide = 0;

    if (valide) {
        if (emplacement == 1) fichier = fopen(FICHIER_SAUVEGARDE_1, "r");
        if (emplacement == 2) fichier = fopen(FICHIER_SAUVEGARDE_2, "r");
        if (emplacement == 3) fichier = fopen(FICHIER_SAUVEGARDE_3, "r");
        if (emplacement == 4) fichier = fopen(FICHIER_SAUVEGARDE_4, "r");
        if (fichier == NULL)
            valide = 0;
    }

    /* recupere la version de la sauvegarde */
    if (valide && fscanf(fichier, "%d", &version) != 1)
        valide = 0;
    if (valide && (version < 1 || version > 4))
        valide = 0;
    if (valide && fscanf(fichier, "%d", &date_sauvegarde) != 1)
        valide = 0;
    if (valide && fscanf(fichier, "%d %d %d", &largeur, &hauteur, &bordures) != 3)
        valide = 0;

    if (valide && (largeur <= 0 || largeur > MAX_GRID_WIDTH ||
        hauteur <= 0 || hauteur > MAX_GRID_HEIGHT ||
        (bordures != 0 && bordures != 1)))
        valide = 0;

    if (valide) {
        clear_grid(&nouvelle_grille);
        nouvelle_grille.width = largeur;
        nouvelle_grille.height = hauteur;
        nouvelle_grille.has_borders = bordures;
    }

    if (valide) {
        if (version == 4) {
            if (fscanf(fichier, "%d %d %d %d %d %d %d %d %d %d",
                &id, &x, &y, &bombes_actives, &bombes_max,
                &special_destruction, &special_square, &explosion,
                &etat_joueur, &score) != 10) valide = 0;
        } else if (version == 3) {
            /* Ignore l'ancien rayon carre lors de la lecture des sauvegardes. */
            if (fscanf(fichier, "%d %d %d %d %d %d %d %d %d %d %d",
                &id, &x, &y, &bombes_actives, &bombes_max,
                &special_destruction, &special_square, &explosion,
                &champ_obsolete, &etat_joueur, &score) != 11) valide = 0;
        } else if (version == 2) {
            if (fscanf(fichier, "%d %d %d %d %d %d %d %d %d %d",
                &id, &x, &y, &bombes_actives, &bombes_max,
                &special_destruction, &special_square, &explosion,
                &champ_obsolete, &etat_joueur) != 10) valide = 0;
            score = 0;
        } else {
            if (fscanf(fichier, "%d %d %d %d %d %d %d %d %d",
                &id, &x, &y, &bombes_actives, &bombes_max,
                &special_destruction, &special_square, &explosion,
                &etat_joueur) != 9) valide = 0;
            score = 0;
        }
    }

    if (valide) {
        nouveau_joueur.id = id;
        nouveau_joueur.p.x = x;
        nouveau_joueur.p.y = y;
        nouveau_joueur.nb_bombe_active = bombes_actives;
        nouveau_joueur.nb_bombe_max = bombes_max;
        nouveau_joueur.nb_special_destruction = special_destruction;
        nouveau_joueur.nb_special_square = special_square;
        nouveau_joueur.explosion.taille_explosion = explosion;
        nouveau_joueur.etat = etat_joueur;
        nouveau_joueur.score = score;

        if (x < 0 || x >= largeur || y < 0 || y >= hauteur)
            valide = 0;
        if (etat_joueur < JOUEUR_MORT || etat_joueur > JOUEUR_VIVANT)
            valide = 0;
    }

    for (ligne = 0; valide && ligne < hauteur; ligne++) {
        for (col = 0; valide && col < largeur; col++) {
            if (fscanf(fichier, "%d %d %d %d %d %d %d %d %d %d",
                &terrain, &bonus, &joueur_id, &explosion_timer,
                &id_bombe, &heure_bombe, &etat_bombe, &type_bombe, &taille_bombe, &touche_bombe) != 10)
                valide = 0;

            if (valide) {
                nouvelle_grille.cells[ligne][col].terrain = terrain;
                nouvelle_grille.cells[ligne][col].bonus = bonus;
                nouvelle_grille.cells[ligne][col].joueur_id = joueur_id;
                nouvelle_grille.cells[ligne][col].explosion_timer = explosion_timer;
                nouvelle_grille.cells[ligne][col].bombe.joueur_id = id_bombe;
                nouvelle_grille.cells[ligne][col].bombe.heure_placement = heure_bombe;
                nouvelle_grille.cells[ligne][col].bombe.etat = etat_bombe;
                nouvelle_grille.cells[ligne][col].bombe.type = type_bombe;
                nouvelle_grille.cells[ligne][col].bombe.niv_explosion.taille_explosion = taille_bombe;
                nouvelle_grille.cells[ligne][col].bombe.touche = touche_bombe;
            }
        }
    }

    if (fichier != NULL && fclose(fichier) != 0)
        valide = 0;

    if (valide) {
        decalage = time(NULL) - date_sauvegarde;

        for (ligne = 0; ligne < hauteur; ligne++) {
            for (col = 0; col < largeur; col++) {
                if (nouvelle_grille.cells[ligne][col].bombe.etat == BOMBE_ACTIVE)
                    nouvelle_grille.cells[ligne][col].bombe.heure_placement += decalage;
            }
        }

        *grille = nouvelle_grille;
        *joueur = nouveau_joueur;
    }

    return valide;
}