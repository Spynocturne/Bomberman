#include <stdio.h>
#include <string.h>
#include <time.h>
#include "../include/sauvegarde.h"

#define FICHIER_SAUVEGARDE "sauvegarde.dat"
#define VERSION_SAUVEGARDE 1

typedef struct {
    char signature[8];
    unsigned int version;
    time_t date_sauvegarde;
    Grid grille;
    Joueur joueur;
} DonneesSauvegarde;

static int donnees_valides(const DonneesSauvegarde *donnees)
{
    int valide = 0;

    if (donnees->grille.width > 0 &&
        donnees->grille.width <= MAX_GRID_WIDTH &&
        donnees->grille.height > 0 &&
        donnees->grille.height <= MAX_GRID_HEIGHT &&
        donnees->joueur.p.x >= 0 &&
        donnees->joueur.p.x < donnees->grille.width &&
        donnees->joueur.p.y >= 0 &&
        donnees->joueur.p.y < donnees->grille.height &&
        donnees->joueur.etat == JOUEUR_VIVANT)
        valide = 1;

    return valide;
}

int sauvegarder_partie(const Grid *grille, const Joueur *joueur)
{
    DonneesSauvegarde donnees;
    FILE *fichier;
    int resultat = 0;
    int ecriture_ok;
    int fermeture_ok;

    memset(&donnees, 0, sizeof(donnees));
    memcpy(donnees.signature, "BOMBER01", sizeof(donnees.signature));
    donnees.version = VERSION_SAUVEGARDE;
    donnees.date_sauvegarde = time(NULL);
    donnees.grille = *grille;
    donnees.joueur = *joueur;

    fichier = fopen(FICHIER_SAUVEGARDE, "wb");
    if (fichier != NULL) {
        ecriture_ok = fwrite(&donnees, sizeof(donnees), 1, fichier) == 1;
        fermeture_ok = fclose(fichier) == 0;
        if (ecriture_ok && fermeture_ok)
            resultat = 1;
    }

    return resultat;
}

int charger_partie(Grid *grille, Joueur *joueur)
{
    DonneesSauvegarde donnees;
    FILE *fichier;
    int resultat = 0;
    int lecture_ok;
    int fermeture_ok;

    fichier = fopen(FICHIER_SAUVEGARDE, "rb");
    if (fichier != NULL) {
        lecture_ok = fread(&donnees, sizeof(donnees), 1, fichier) == 1;
        fermeture_ok = fclose(fichier) == 0;
        if (lecture_ok && fermeture_ok) {
            if (memcmp(donnees.signature, "BOMBER01",
                       sizeof(donnees.signature)) == 0 &&
                donnees.version == VERSION_SAUVEGARDE &&
                donnees_valides(&donnees)) {
                time_t decalage = time(NULL) - donnees.date_sauvegarde;
                int x;
                int y;

                *grille = donnees.grille;
                *joueur = donnees.joueur;
                for (y = 0; y < grille->height; y++) {
                    for (x = 0; x < grille->width; x++) {
                        Bombe *bombe = &grille->cells[y][x].bombe;

                        if (bombe->etat == BOMBE_ACTIVE)
                            bombe->heure_placement += decalage;
                    }
                }
                resultat = 1;
            }
        }
    }

    return resultat;
}
