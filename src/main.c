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
#include "../include/fin_partie.h"


/* Programme principal */
int main()
{
    Grid grille;
    Joueur joueur;
    
    int niveau;
    int res;
    int score_conserve;

    Assets_Grille assets = {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, NULL, NULL, NULL, NULL, NULL
    };

    int choix;
    int quitter = 0;
    int emplacement = 1;
    int nouvel_emplacement;

    int x;
    int y;

    Score tab[NB_SCORE] = {0};

    /* Initialisation du hasard */
    srand((unsigned int)time(NULL));

    /* Creation de la fenetre */
    MLV_create_window(
        "Bomberman",
        "Test affichage grille",
        760,
        760
    );

    /* Menu principal */
    while (quitter != 1) {

        choix = afficher_menu();

        /* NOUVELLE PARTIE */
        if (choix == MENU_NOUVELLE_PARTIE) {

            niveau = 1;
            init_grid(&grille, niveau);
            init_joueur(&joueur);
            emplacement = 1;
            res =0;

            /*boucle des niveaux*/
            while (res != 2 && res != 3){
                res = jouer_partie( &grille, &joueur,&assets, &emplacement);
                
                if(res == 1){ /*quand on a gagner*/
                    if(afficher_victoire(niveau)==1){
                        niveau++;
                        score_conserve = joueur.score;
                        init_grid(&grille, niveau);
                        init_joueur(&joueur);
                        joueur.score = score_conserve;
                    }
                    else{
                        res =3;
                    }
                }
                else if (res ==2){
                    afficher_defaite(joueur.score);
                }
            }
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

        /* CHARGER PARTIE */
        else if (choix == MENU_CHARGER_PARTIE) {

            nouvel_emplacement =
                afficher_menu_charger_partie(&grille, &joueur);

            if (nouvel_emplacement != 0) {

                emplacement = nouvel_emplacement;

                jouer_partie(
                    &grille,
                    &joueur,
                    &assets,
                    &emplacement
                );
            }
        }

        /* QUITTER */
        else if (choix == MENU_QUITTER) {

            quitter = 1;
        }
    }

    /* Fermeture de la fenetre */
    MLV_free_window();

    exit(EXIT_SUCCESS);
}
