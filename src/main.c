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

#define DELAI_DEPLACEMENT_FRAMES 10


/* Decaler les horloges des bombes actives */
static void decaler_horloges_bombes(Grid *grille, time_t decalage)
{
    int x;
    int y;

    for (y = 0; y < grille->height; y++) {
        for (x = 0; x < grille->width; x++) {

            Bombe *bombe = &grille->cells[y][x].bombe;

            if (bombe->etat == BOMBE_ACTIVE) {
                bombe->heure_placement += decalage;
            }
        }
    }
}


/* Enregistrer le score du joueur */
static void enregistrer_score(Joueur *joueur)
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
static void afficher_score_joueur(int score)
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


/* Gerer une partie */
static void jouer_partie(
    Grid *grille,
    Joueur *joueur,
    Assets_Grille *assets,
    int *emplacement)
{
    int en_jeu = 1;
    int delai_deplacement = 0;

    ToucheClavier touche_p1;

    struct timespec debut;
    struct timespec fin;

    long temps_ecoule;

    /* Chargement des images */
    charger_assets_grille(assets);

    /* Boucle de jeu - image par image */
    while (en_jeu) {

        /* Recuperation du temps au debut de l'image */
        clock_gettime(CLOCK_REALTIME, &debut);

        /* Affichage de l'image courante */
        MLV_clear_window(MLV_COLOR_BLACK);

        afficher_grille(*grille, *assets);

        afficher_joueur(*joueur, *assets);

        /* Affichage du score */
        afficher_score_joueur(joueur->score);

        MLV_actualise_window();

        /* Recuperation des touches */
        touche_p1 = get_event();

        /* Resolution des evenements */
        if (touche_p1 == ESCAPE) {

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

                    int nouvel_emplacement;

                    nouvel_emplacement =
                        afficher_menu_charger_partie(grille, joueur);

                    if (nouvel_emplacement != 0) {

                        *emplacement = nouvel_emplacement;

                        message = "Partie chargee.";

                        debut_pause = time(NULL);

                        delai_deplacement = 0;

                    } else {

                        message = "Chargement annule.";
                    }
                }

                /* MENU PRINCIPAL */
                else if (action_pause == PAUSE_MENU_PRINCIPAL) {

                    menu_pause_actif = 0;

                    en_jeu = 0;
                }
            }

            /* Prise en compte du temps passe en pause */
            if (en_jeu) {

                decaler_horloges_bombes(
                    grille,
                    time(NULL) - debut_pause
                );
            }
        }

        /* Mise a jour du jeu */
        else {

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

                avancer_joueur(grille, joueur, 0, -1);

                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_DOWN)
                       == MLV_PRESSED) {

                avancer_joueur(grille, joueur, 0, 1);

                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_LEFT)
                       == MLV_PRESSED) {

                avancer_joueur(grille, joueur, -1, 0);

                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_RIGHT)
                       == MLV_PRESSED) {

                avancer_joueur(grille, joueur, 1, 0);

                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_z)
                       == MLV_PRESSED) {

                avancer_joueur(grille, joueur, 0, -1);

                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_s)
                       == MLV_PRESSED) {

                avancer_joueur(grille, joueur, 0, 1);

                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_q)
                       == MLV_PRESSED) {

                avancer_joueur(grille, joueur, -1, 0);

                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;

            } else if (MLV_get_keyboard_state(MLV_KEYBOARD_d)
                       == MLV_PRESSED) {

                avancer_joueur(grille, joueur, 1, 0);

                delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
            }

            /* Gestion des bombes et des collisions */
            gerer_bombes(grille, joueur);

            /* Verification de la mort du joueur */
            if (joueur->etat == JOUEUR_MORT) {
                en_jeu = 0;
            }
        }

        /* Recuperation du temps a la fin de l'image */
        clock_gettime(CLOCK_REALTIME, &fin);

        /* Calcul du temps passe en millisecondes */
        temps_ecoule =
            (fin.tv_sec - debut.tv_sec) * 1000
            + (fin.tv_nsec - debut.tv_nsec) / 1000000;

        /* Attente si l'image a ete trop rapide */
        if (temps_ecoule < 16) {

            MLV_wait_milliseconds((int)(16 - temps_ecoule));
        }
    }

    /* Liberation des images */
    liberer_assets_grille(assets);

    /* Enregistrement du score si le joueur est mort */
    if (joueur->etat == JOUEUR_MORT) {

        enregistrer_score(joueur);
    }
}


/* Programme principal */
int main()
{
    Grid grille;
    Joueur joueur;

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

            init_grid(&grille, 1);

            init_joueur(&joueur);

            emplacement = 1;

            jouer_partie(
                &grille,
                &joueur,
                &assets,
                &emplacement
            );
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
