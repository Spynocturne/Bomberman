#include <MLV/MLV_all.h>
#include <stdio.h>
#include <stdlib.h>
#include "../include/gestion_score.h"
#include "../include/score.h"

/* Enregistrer le score du joueur */
void enregistrer_score(Joueur *joueur)
{
    char *nom = NULL;
    Score tab[NB_SCORE];

    init_classement(tab, NB_SCORE);
    score_charger(tab, NB_SCORE);

    MLV_clear_window(MLV_COLOR_BLACK);

    MLV_draw_text(200, 200, "PARTIE TERMINEE !",
                  MLV_COLOR_GOLD);

    MLV_draw_text(200, 250, "Entrez votre pseudo :",
                  MLV_COLOR_WHITE);

    MLV_actualise_window();

    MLV_wait_input_box(
        200, 300, 360, 50,
        MLV_COLOR_WHITE,
        MLV_COLOR_BLACK,
        MLV_COLOR_WHITE,
        "Votre pseudo : ",
        &nom
    );

    if (nom != NULL && nom[0] != '\0') {

        ajouter_score(tab, NB_SCORE, nom, joueur->score);

        score_trier(tab, NB_SCORE);

        score_sauvegarder(tab, NB_SCORE);
    }

    if (nom != NULL) {
        free(nom);
    }
}

/* Afficher le score du joueur sans sprintf */
void afficher_score_joueur(int score)
{
    char texte[20];
    int i;
    int nombre;
    int chiffre;
    int debut;
    int fin;
    char temporaire;

    i = 0;
    nombre = score;

    if (nombre == 0) {
        texte[i] = '0';
        i++;
    }

    while (nombre > 0) {
        chiffre = nombre % 10;
        texte[i] = '0' + chiffre;
        i++;
        nombre = nombre / 10;
    }

    texte[i] = '\0';

    debut = 0;
    fin = i - 1;

    while (debut < fin) {
        temporaire = texte[debut];
        texte[debut] = texte[fin];
        texte[fin] = temporaire;

        debut++;
        fin--;
    }

    MLV_draw_text(20, 15, "SCORE :", MLV_COLOR_GOLD);

    MLV_draw_text(110, 15, texte, MLV_COLOR_WHITE);
}
