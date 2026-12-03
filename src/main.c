#include <MLV/MLV_all.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/affichage_grille.h"
#include "../include/menu.h"
#include "../include/controls.h"
#include "../include/gestion_bombe.h"
#include "../include/score.h"

#define DELAI_DEPLACEMENT_FRAMES 10

int main(){
    Grid grille;
    Joueur joueur;
    Assets_Grille assets = {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, NULL, NULL, NULL, NULL, NULL
    };
    int choix; /* l'utilisateur fait un choix par exemple il lance une nv partie */
    int quitter = 0; /* par defaut on ne quitte pas le jeu */
    int en_jeu;
    int delai_deplacement;

    ToucheClavier touche_p1;
    srand((unsigned int)time(NULL));

    /* cree la fenetre */
    MLV_create_window("Bomberman", "Test affichage grille", 760, 760);

    /* menu */

    while (quitter != 1){

        choix = afficher_menu();
        
        if (choix == MENU_NOUVELLE_PARTIE) {

            init_grid(&grille, 1);
            init_joueur(&joueur);
            charger_assets_grille(&assets);
            
            en_jeu = 1;
            delai_deplacement = 0;

            while (en_jeu){

                MLV_clear_window(MLV_COLOR_BLACK);
                afficher_grille(grille, assets); /* affiche le niveau */
                afficher_joueur(joueur, assets); /* affiche le joueur par defaut c'est un rectangle rouge */
                MLV_actualise_window();

                /* Deplacements */
                /* Recuperation des touches */
                touche_p1 = get_event();

                switch (touche_p1) {

                    case ESCAPE:
                        en_jeu = 0;
                        break;

                    case SPACE:
                        poser_bombe(&grille, &joueur, joueur.p);
                        break;

                    case B:
                        poser_bombe_puissante(&grille, &joueur, joueur.p);
                        break;

                    case N:
                        poser_bombe_carre(&grille, &joueur, joueur.p);
                        break;

                    default:
                        break;
                }

                if (delai_deplacement > 0) {
                    delai_deplacement--;
                } else if (MLV_get_keyboard_state(MLV_KEYBOARD_UP) == MLV_PRESSED) {
                    avancer_joueur(&grille, &joueur, 0, -1);
                    delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                } else if (MLV_get_keyboard_state(MLV_KEYBOARD_DOWN) == MLV_PRESSED) {
                    avancer_joueur(&grille, &joueur, 0, 1);
                    delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                } else if (MLV_get_keyboard_state(MLV_KEYBOARD_LEFT) == MLV_PRESSED) {
                    avancer_joueur(&grille, &joueur, -1, 0);
                    delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                } else if (MLV_get_keyboard_state(MLV_KEYBOARD_RIGHT) == MLV_PRESSED) {
                    avancer_joueur(&grille, &joueur, 1, 0);
                    delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                } else if (MLV_get_keyboard_state(MLV_KEYBOARD_z) == MLV_PRESSED) {
                    avancer_joueur(&grille, &joueur, 0, -1);
                    delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                } else if (MLV_get_keyboard_state(MLV_KEYBOARD_s) == MLV_PRESSED) {
                    avancer_joueur(&grille, &joueur, 0, 1);
                    delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                } else if (MLV_get_keyboard_state(MLV_KEYBOARD_q) == MLV_PRESSED) {
                    avancer_joueur(&grille, &joueur, -1, 0);
                    delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                } else if (MLV_get_keyboard_state(MLV_KEYBOARD_d) == MLV_PRESSED) {
                    avancer_joueur(&grille, &joueur, 1, 0);
                    delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                }

                /* Gestion des bombes */
                gerer_bombes(&grille, &joueur);
                if (joueur.etat == JOUEUR_MORT)
                    en_jeu = 0;

                MLV_wait_milliseconds(16);
            }

            liberer_assets_grille(&assets);      
        }

        else if (choix == MENU_MEILLEURS_SCORES) {
            afficher_meilleurs_scores();
        }

        else if (choix == MENU_CHARGER_PARTIE) {
            /* A faire plus tard */
        }

        else if (choix == MENU_QUITTER) {
            quitter = 1;
        }
    }

    MLV_free_window();
    exit(EXIT_SUCCESS);
}