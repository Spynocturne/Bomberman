#include <MLV/MLV_all.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/affichage_grille.h"
#include "../include/menu.h"
#include "../include/menu_pause.h"
#include "../include/controls.h"
#include "../include/gestion_bombe.h"
#include "../include/sauvegarde.h"
#include "../include/affiche_score.h"
#include "../include/score.h"

#define DELAI_DEPLACEMENT_FRAMES 10

static void decaler_horloges_bombes(Grid *grille, time_t decalage)
{
    int x;
    int y;

    for (y = 0; y < grille->height; y++) {
        for (x = 0; x < grille->width; x++) {
            Bombe *bombe = &grille->cells[y][x].bombe;

            if (bombe->etat == BOMBE_ACTIVE)
                bombe->heure_placement += decalage;
        }
    }
}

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
    int x, y;

    Score tab[NB_SCORE] = {0};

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

                if (touche_p1 == ESCAPE) {
                    choix_pause action_pause;
                    char *message = NULL;
                    time_t debut_pause = time(NULL);
                    int menu_pause_actif = 1;

                    while (menu_pause_actif) {
                        action_pause = afficher_menu_pause(message);

                        if (action_pause == PAUSE_SAUVEGARDER) {
                            if (sauvegarder_partie(&grille, &joueur, 1))
                                message = "Partie sauvegardee.";
                            else
                                message = "Erreur: sauvegarde impossible.";
                        } else if (action_pause == PAUSE_CHARGER) {
                            if (charger_partie(&grille, &joueur, 1)) {
                                message = "Partie chargee.";
                                debut_pause = time(NULL);
                            } else {
                                message = "Aucune sauvegarde valide.";
                            }
                        } else {
                            menu_pause_actif = 0;
                            if (action_pause == PAUSE_MENU_PRINCIPAL)
                                en_jeu = 0;
                        }
                    }

                    if (en_jeu)
                        decaler_horloges_bombes(
                            &grille, time(NULL) - debut_pause
                        );
                } else {
                    switch (touche_p1) {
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
                    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_UP) ==
                               MLV_PRESSED) {
                        avancer_joueur(&grille, &joueur, 0, -1);
                        delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_DOWN) ==
                               MLV_PRESSED) {
                        avancer_joueur(&grille, &joueur, 0, 1);
                        delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_LEFT) ==
                               MLV_PRESSED) {
                        avancer_joueur(&grille, &joueur, -1, 0);
                        delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_RIGHT) ==
                               MLV_PRESSED) {
                        avancer_joueur(&grille, &joueur, 1, 0);
                        delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_z) ==
                               MLV_PRESSED) {
                        avancer_joueur(&grille, &joueur, 0, -1);
                        delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_s) ==
                               MLV_PRESSED) {
                        avancer_joueur(&grille, &joueur, 0, 1);
                        delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_q) ==
                               MLV_PRESSED) {
                        avancer_joueur(&grille, &joueur, -1, 0);
                        delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_d) ==
                               MLV_PRESSED) {
                        avancer_joueur(&grille, &joueur, 1, 0);
                        delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
                    }

                    gerer_bombes(&grille, &joueur);
                    if (joueur.etat == JOUEUR_MORT)
                        en_jeu = 0;
                }

                MLV_wait_milliseconds(16);
            }

            liberer_assets_grille(&assets);      
        }

        else if (choix == MENU_MEILLEURS_SCORES) {
            MLV_clear_window(MLV_COLOR_BLACK);
            afficher_score(tab, NB_SCORE);
            MLV_actualise_window();
            MLV_wait_mouse(&x, &y);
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