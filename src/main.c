#include <MLV/MLV_all.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/affichage_grille.h"
#include "../include/menu.h"
#include "../include/menu_charger_partie.h"
#include "../include/controls.h"
#include "../include/affiche_score.h"
#include "../include/score.h"
#include "../include/gestion_score.h"
#include "../include/partie.h"
#include "../include/affichage_partie.h"

int main()
{
    /* une grille */
    Grid grille;

    /* un joueur */
    Joueur joueur;

    /* initialisation des assets par defaut NULL */
    Assets_Grille assets = {NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL};

    int choix, quitter = 0, emplacement = 1, nouvel_emplacement, x, y;
    int quitter_partie, partie_en_cours, delai_deplacement;
    int temps_jeu, temps_termine, niveau;

    /* variables pour la boucle de jeu */
    Animation_Joueur animation = {0, 0, 0, 0};
    time_t debut_jeu;
    struct timespec debut, fin;

    /* initialise le classement des scores */
    Score tab[NB_SCORE] = {0};

    srand(time(NULL));

    /* creation de la fenetre */
    MLV_create_window("Bomberman", "affichage du jeu", 760, 760);

    /* menu principal */
    while (quitter != 1) {
        partie_en_cours = 0;
        choix = afficher_menu();

        /* nouvelle partie */
        if (choix == MENU_NOUVELLE_PARTIE) {
            init_grid(&grille, 1);
            init_joueur(&joueur);
            emplacement = 1;
            partie_en_cours = 1;
        }

        /* meilleurs scores */
        else if (choix == MENU_MEILLEURS_SCORES) {
            init_classement(tab, NB_SCORE);
            score_charger(tab, NB_SCORE);

            MLV_clear_window(MLV_COLOR_BLACK);
            afficher_score(tab, NB_SCORE);
            MLV_actualise_window();
            MLV_wait_mouse(&x, &y);
        }

        /* charger une partie */
        else if (choix == MENU_CHARGER_PARTIE) {
            nouvel_emplacement = afficher_menu_charger_partie(&grille, &joueur);

            if (nouvel_emplacement != 0) {
                emplacement = nouvel_emplacement;
                partie_en_cours = 1;
            }
        }

        /* quitter */
        else if (choix == MENU_QUITTER) {
            quitter = 1;
        }

        /* lancement de la partie */
        if (partie_en_cours == 1) {
            quitter_partie = 0;
            delai_deplacement = 0;
            temps_jeu = 0;
            temps_termine = 0;
            niveau = 1;

            animation.depart_x = 0;
            animation.depart_y = 0;
            animation.frame = 0;
            animation.active = 0;

            /* charge les images et demarre le chronometre */
            charger_assets_grille(&assets);
            debut_jeu = time(NULL);

            /* boucle de jeu - image par image */
            while (!quitter_partie) {

                /* recuperation du temps au debut de l'image */
                clock_gettime(CLOCK_REALTIME, &debut);

                /* affiche l'image, traite les evenements et met a jour le jeu */
                traiter_image(&grille, &joueur, &assets, &emplacement,
                    &quitter_partie, &delai_deplacement, &animation,
                    &debut_jeu, &temps_jeu, &temps_termine, &niveau);

                /* recuperation du temps a la fin de l'image */
                clock_gettime(CLOCK_REALTIME, &fin);

                /* calcul du temps passe et attente si necessaire */
                attendre_fin_de_frame(debut, fin);
            }

            /* libere les images avant de quitter la partie */
            liberer_assets_grille(&assets);

            /* enregistre le score apres une defaite ou un timeout */
            if (joueur.etat == JOUEUR_MORT || temps_termine == 1) {
                enregistrer_score(&joueur);
            }
        }
    }

    /* fermeture de la fenetre */
    MLV_free_window();

    return EXIT_SUCCESS;
}