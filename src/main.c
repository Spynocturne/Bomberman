#include <MLV/MLV_all.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/affichage_grille.h"
#include "../include/menu.h"
#include "../include/menu_pause.h"
#include "../include/menu_charger_partie.h"
#include "../include/controls.h"
#include "../include/gestion_bombe.h"
#include "../include/sauvegarde.h"
#include "../include/affiche_score.h"
#include "../include/score.h"
#include "../include/menu_sauvegarder_partie.h"
#include "../include/partie.h"
#include "../include/niveau.h"

/**
 * @file main.c
 * @brief Point d'entree et orchestration des ecrans du jeu.
 */

int main()
{
    /* une grille */
    Grid grille; 
    /* un joueur */
    Joueur joueur; 
    /* initialisation des assets par defaut NULL */
    Assets_Grille assets = { 
        NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, NULL, NULL, NULL, NULL, NULL
    };

    int choix, quitter = 0, emplacement = 1, nouvel_emplacement, x, y;

    /* initialise le classement des scores */
    Score tab[NB_SCORE] = {0};

    srand(time(NULL));

    /* creation de la fenetre */
    MLV_create_window("Bomberman", "affichage du jeu", 760, 760);

    /* menu principal */
    while (quitter != 1) {

        choix = afficher_menu();

        /* NOUVELLE PARTIE */
        if (choix == MENU_NOUVELLE_PARTIE) {
            init_grid(&grille, 1);
            
            init_joueur(&joueur);
            
            emplacement = 1;
            
            jouer_partie(&grille, &joueur, &assets, &emplacement);
        }

        /* MEILLEURS SCORES */
        else if (choix == MENU_MEILLEURS_SCORES) {
            init_classement(tab, NB_SCORE);

            score_charger(tab, NB_SCORE);

            MLV_clear_window(MLV_COLOR_BLACK);

            afficher_score(tab, NB_SCORE);

            MLV_actualise_window();

            MLV_wait_mouse(&x, &y);
        }

        /* CHARGER UNE PARTIE */
        else if (choix == MENU_CHARGER_PARTIE) {
            nouvel_emplacement = afficher_menu_charger_partie(&grille, &joueur);

            if (nouvel_emplacement != 0) {

                emplacement = nouvel_emplacement;
                jouer_partie(&grille, &joueur, &assets, &emplacement);
            }
        }

        /* QUITTER */
        else if (choix == MENU_QUITTER) {

            quitter = 1;
        }
    }

    /* fermeture de la fenetre */
    MLV_free_window();

    return EXIT_SUCCESS;
}
