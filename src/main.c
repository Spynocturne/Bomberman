#include <MLV/MLV_all.h>
#include <stdio.h>
#include <stdlib.h>
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/affichage_grille.h"
#include "../include/menu.h"
#include "../include/controls.h"
#include "../include/gestion_bombe.h"

int main(){
    Grid grille;
    Joueur joueur;
    Assets_Grille assets = {NULL, NULL, NULL, NULL};
    int choix; /* l'utilisateur fait un choix par exemple il lance une nv partie */
    int quitter = 0; /* par defaut on ne quitte pas le jeu */
    int en_jeu;

    ToucheClavier touche_p1;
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

                    default:
                        break;
                }

                /* Deplacement avec les fleches */
                if (MLV_get_keyboard_state(MLV_KEYBOARD_UP) == MLV_PRESSED)
                        avancer_joueur(&grille, &joueur, 0, -1);
                    
                if (MLV_get_keyboard_state(MLV_KEYBOARD_DOWN) == MLV_PRESSED)
                    avancer_joueur(&grille, &joueur, 0, 1);
                    
                if (MLV_get_keyboard_state(MLV_KEYBOARD_LEFT) == MLV_PRESSED)
                    avancer_joueur(&grille, &joueur, -1, 0);

                if (MLV_get_keyboard_state(MLV_KEYBOARD_RIGHT) == MLV_PRESSED)
                        avancer_joueur(&grille, &joueur, 1, 0);
                /* Deplacement avec ZQSD */
                
                if (MLV_get_keyboard_state(MLV_KEYBOARD_z) == MLV_PRESSED)
                    avancer_joueur(&grille, &joueur, 0, -1);

                if (MLV_get_keyboard_state(MLV_KEYBOARD_s) == MLV_PRESSED)
                    avancer_joueur(&grille, &joueur, 0, 1);

                if (MLV_get_keyboard_state(MLV_KEYBOARD_q) == MLV_PRESSED)
                    avancer_joueur(&grille, &joueur, -1, 0);

                if (MLV_get_keyboard_state(MLV_KEYBOARD_d) == MLV_PRESSED)
                    avancer_joueur(&grille, &joueur, 1, 0);

                /* Gestion des bombes */
                gerer_bombes(&grille, &joueur);
                if (joueur.etat == JOUEUR_MORT)
                    en_jeu = 0;

                MLV_wait_milliseconds(16);
            }

            liberer_assets_grille(&assets);      
        }

        else if (choix == MENU_MEILLEURS_SCORES) {
            /* Rien pour le moment */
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