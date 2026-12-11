#include <MLV/MLV_all.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/affichage_grille.h"
#include "../include/partie.h"
#include "../include/temp.h"
#include "../include/gestion_pause.h"
#include "../include/gestion_score.h"
#include "../include/menu_pause.h"
#include "../include/menu_charger_partie.h"
#include "../include/menu_sauvegarder_partie.h"
#include "../include/controls.h"
#include "../include/gestion_bombe.h"
#include "../include/sauvegarde.h"
#include "../include/niveau.h"
#include "../include/gestion_victoire.h"
#include "../include/affiche_victoire.h"

/**
 * @file partie.c
 * @brief Boucle d'execution, rendu et mise a jour d'une partie.
 */

/* Nombre d'images entre deux deplacements. */
#define DELAI_DEPLACEMENT_FRAMES 10
#define ANIMATION_DEPLACEMENT_FRAMES 8

/* Duree maximale d'une partie en secondes. */
#define TEMPS_LIMITE 300 /*5min*/


void jouer_partie(
    Grid *grille,
    Joueur *joueur,
    Assets_Grille *assets,
    int *emplacement)
{
    int quitter = 0;
    int delai_deplacement = 0;
    int animation_active = 0;
    int animation_frame = 0;
    int animation_depart_x = 0;
    int animation_depart_y = 0;
    int deplacement_x = 0;
    int deplacement_y = 0;
    int deplacement_demande = 0;
    int joueur_x;
    int joueur_y;
    int temps_jeu = 0;
    int temps_termine = 0;

    int niveau = 1;

    ToucheClavier touche_p1;

    time_t debut_jeu;
    time_t temps_actuel;

    struct timespec debut;
    struct timespec fin;

    long temps_ecoule;

    /* Chargement des images */
    charger_assets_grille(assets);

    /* Initialisation du timer */
    debut_jeu = time(NULL);

    /* Boucle de jeu */
    while (!quitter) {

        /* Recuperation du temps au debut de l'image */
        clock_gettime(CLOCK_REALTIME, &debut);


        /* AFFICHAGE DE L'IMAGE */

        MLV_clear_window(MLV_COLOR_BLACK);

        afficher_grille(*grille, *assets);

        if (animation_active) {
            joueur_x = animation_depart_x
                + (joueur->p.x * TAILLE_CASE - animation_depart_x) * animation_frame
                    / ANIMATION_DEPLACEMENT_FRAMES;
            joueur_y = animation_depart_y
                + (joueur->p.y * TAILLE_CASE - animation_depart_y) * animation_frame
                    / ANIMATION_DEPLACEMENT_FRAMES;
        } else {
            joueur_x = joueur->p.x * TAILLE_CASE;
            joueur_y = joueur->p.y * TAILLE_CASE;
        }
        afficher_joueur(*joueur, *assets, joueur_x, joueur_y);

        if (animation_active) {
            animation_frame++;
            if (animation_frame > ANIMATION_DEPLACEMENT_FRAMES) {
                animation_active = 0;
            }
        }

        /* Affichage du score */
        afficher_score_joueur(joueur->score);

        /* Calcul du temps */
        temps_actuel = time(NULL);

        temps_jeu = (int)difftime(
            temps_actuel,
            debut_jeu
        );

        /* Affichage du timer */
        afficher_timer(temps_jeu);

        MLV_actualise_window();


        /* Verification de la limite de temps */
        if (temps_jeu >= TEMPS_LIMITE) {

            quitter = 1;
            temps_termine = 1;
        }


        /* RECUPERATION DES EVENEMENTS */

        if (!quitter) {
            touche_p1 = get_event();
        }


        /* RESOLUTION DES EVENEMENTS */

        if (!quitter && touche_p1 == ESCAPE) {

            choix_pause action_pause;
            char *message = NULL;

            time_t debut_pause = time(NULL);

            int menu_pause_actif = 1;

            while (menu_pause_actif) {

                int nouvel_emplacement;

                action_pause = afficher_menu_pause(message);

                /* REPRENDRE */
                if (action_pause == PAUSE_REPRENDRE) {

                    menu_pause_actif = 0;
                }

                /* SAUVEGARDER */
                else if (action_pause == PAUSE_SAUVEGARDER) {

                    nouvel_emplacement =
                        afficher_menu_sauvegarder_partie();

                    if (nouvel_emplacement != 0) {

                        if (sauvegarder_partie(
                                grille,
                                joueur,
                                nouvel_emplacement)) {

                            *emplacement = nouvel_emplacement;

                            message = "Partie sauvegardee.";

                        } else {

                            message = "Erreur: sauvegarde impossible.";
                        }

                    } else {

                        message = "Sauvegarde annulee.";
                    }
                }

                /* CHARGER UNE PARTIE */
                else if (action_pause == PAUSE_CHARGER) {

                    nouvel_emplacement =
                        afficher_menu_charger_partie(grille, joueur);

                    if (nouvel_emplacement != 0) {

                        *emplacement = nouvel_emplacement;

                        message = "Partie chargee.";

                        delai_deplacement = 0;
                        animation_active = 0;

                    } else {

                        message = "Chargement annule.";
                    }
                }

                /* MENU PRINCIPAL */
                else if (action_pause == PAUSE_MENU_PRINCIPAL) {

                    menu_pause_actif = 0;

                    quitter = 1;
                }
            }

            /* Prise en compte du temps passe en pause */
            if (!quitter) {

                decaler_horloges_bombes(
                    grille,
                    time(NULL) - debut_pause
                );

                /* Le timer ne compte pas la pause */
                debut_jeu += time(NULL) - debut_pause;
            }
        }


        /* MISE A JOUR DU JEU */

        else if (!quitter) {

            /* Gestion des bombes */
            switch (touche_p1) {

                case SPACE:
                    poser_bombe(grille, joueur, joueur->p);
                    break;

                case B:
                    poser_bombe_puissante(grille, joueur, joueur->p);
                    break;

                case N:
                    poser_bombe_carre(grille, joueur, joueur->p);
                    break;

                default:
                    break;
            }


            /* Deplacement du joueur */

            if (delai_deplacement > 0) {

                delai_deplacement--;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_UP)
                       == MLV_PRESSED) {
                deplacement_y = -1;
                deplacement_demande = 1;
                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_DOWN)
                       == MLV_PRESSED) {
                deplacement_y = 1;
                deplacement_demande = 1;
                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_LEFT)
                       == MLV_PRESSED) {
                deplacement_x = -1;
                deplacement_demande = 1;
                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_RIGHT)
                       == MLV_PRESSED) {
                deplacement_x = 1;
                deplacement_demande = 1;
                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_z)
                       == MLV_PRESSED) {
                deplacement_y = -1;
                deplacement_demande = 1;
                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_s)
                       == MLV_PRESSED) {
                deplacement_y = 1;
                deplacement_demande = 1;
                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_q)
                       == MLV_PRESSED) {
                deplacement_x = -1;
                deplacement_demande = 1;
                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_d)
                       == MLV_PRESSED) {
                deplacement_x = 1;
                deplacement_demande = 1;
                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
            }

            if (deplacement_demande) {
                animation_depart_x = joueur->p.x * TAILLE_CASE;
                animation_depart_y = joueur->p.y * TAILLE_CASE;

                if (avancer_joueur(grille, joueur, deplacement_x, deplacement_y)) {
                    animation_frame = 1;
                    animation_active = 1;
                }

                deplacement_x = 0;
                deplacement_y = 0;
                deplacement_demande = 0;
            }
        }


        /* GESTION DES BOMBES ET DE LA VICTOIRE */

        if (!quitter) {

            gerer_bombes(grille, joueur);

            /* Verification de la mort du joueur */
            if (joueur->etat == JOUEUR_MORT) {

                quitter = 1;
            }

            /* Verification de la victoire */
            else if (verifie_tous_murs_detruit(grille)) {

                /* Affichage de l'ecran de victoire */
                afficher_victoire(niveau);

                /* Passage au niveau suivant */
                niveau++;

                /* Remise a zero du timer */
                debut_jeu = time(NULL);
                temps_jeu = 0;

                /* Reinitialisation de la grille */
                init_grid(grille, 1);

                /* Nouvelle generation aleatoire */
                generer_niveau_aleatoire(grille);

                /* Repositionnement du joueur */
                joueur->p.x = 1;
                joueur->p.y = 1;

                /* Remise a zero des bombes actives */
                joueur->nb_bombe_active = 0;
                joueur->nb_bombe_max = MIN_BOMBS;
                joueur->nb_special_destruction=0;
                joueur->nb_special_square=0;
                joueur->explosion.taille_explosion = 2;
                joueur->rayon_bombe_carre = RAYON_BOMBE_CARRE_INITIAL;

                /* Le joueur reste vivant */
                joueur->etat = JOUEUR_VIVANT;

                /* Reinitialisation du deplacement */
                delai_deplacement = 0;
                animation_active = 0;
            }
        }


        /* RECUPERATION DU TEMPS A LA FIN DE L'IMAGE */

        clock_gettime(CLOCK_REALTIME, &fin);


        /* CALCUL DU TEMPS PASSE EN MILLISECONDES */

        temps_ecoule =
            (fin.tv_sec - debut.tv_sec) * 1000
            + (fin.tv_nsec - debut.tv_nsec) / 1000000;


        /* ATTENTE SI L'IMAGE A ETE TROP RAPIDE */

        if (temps_ecoule < 16) {

            MLV_wait_milliseconds((int)(16 - temps_ecoule));
        }
    }


    /* LIBERATION DES IMAGES */

    liberer_assets_grille(assets);


    /* ENREGISTREMENT DU SCORE */

    if (joueur->etat == JOUEUR_MORT || temps_termine == 1) {

        enregistrer_score(joueur);
    }
}
