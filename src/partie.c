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
 * @brief Boucle de jeu mise a jour pendant la partie.
 */

/* Nombre d'images entre deux deplacements. */
#define DELAI_DEPLACEMENT_FRAMES 10
#define ANIMATION_DEPLACEMENT_FRAMES 8

/* Duree maximale d'une partie en secondes. */
#define TEMPS_LIMITE 300 /*5min*/


/**
 * @brief Dessine la grille, le joueur, le score et le temps de jeu.
 * @param grille Grille a afficher.
 * @param joueur Joueur a afficher.
 * @param assets Images utilisees pour le rendu.
 * @param animation Etat de l'animation du joueur, avance d'une image.
 * @param debut_jeu Heure de debut du temps de jeu, hors pauses.
 * @return Temps de jeu ecoule en secondes.
 */
static int afficher_frame(
    Grid *grille,
    Joueur *joueur,
    Assets_Grille *assets,
    Animation_Joueur *animation,
    time_t debut_jeu)
{
    int joueur_x;
    int joueur_y;
    int temps_jeu;

    /* Reconstruit l'image complete de la partie. */
    MLV_clear_window(MLV_COLOR_BLACK);
    afficher_grille(*grille, *assets);

    /* Calcule la position en pixels entre la case de depart et d'arrivee. */
    if (animation->active) {
        joueur_x = animation->depart_x
            + (joueur->p.x * TAILLE_CASE - animation->depart_x)
                * animation->frame / ANIMATION_DEPLACEMENT_FRAMES;
        joueur_y = animation->depart_y
            + (joueur->p.y * TAILLE_CASE - animation->depart_y)
                * animation->frame / ANIMATION_DEPLACEMENT_FRAMES;
    } else {
        joueur_x = joueur->p.x * TAILLE_CASE;
        joueur_y = joueur->p.y * TAILLE_CASE;
    }

    afficher_joueur(*joueur, *assets, joueur_x, joueur_y);

    /* Fait avancer l'animation . */
    if (animation->active) {
        animation->frame++;
        if (animation->frame > ANIMATION_DEPLACEMENT_FRAMES) {
            animation->active = 0;
        }
    }

    /* Met a jour les information de la grille. */
    afficher_score_joueur(joueur->score);
    temps_jeu = (int)difftime(time(NULL), debut_jeu);
    afficher_timer(temps_jeu);
    MLV_actualise_window();

    return temps_jeu;
}

/**
 * @brief Traite une commande de pose de bombe.
 * @param touche Touche declenchant eventuellement une bombe.
 * @param grille Grille de jeu a modifier.
 * @param joueur Joueur qui pose la bombe.
 */
static void gerer_action(ToucheClavier touche, Grid *grille, Joueur *joueur)
{
    /* Les touches SPACE, B et N posent chacune un type de bombe. */
    switch (touche) {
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
}

/**
 * @brief Lit les touches de direction et tente un deplacement du joueur.
 * @param grille Grille utilisee pour valider le deplacement.
 * @param joueur Joueur a deplacer.
 * @param delai_deplacement Delai restant avant le prochain deplacement.
 * @param animation Etat de l'animation a initialiser en cas de deplacement valide.
 */
static void gerer_deplacement(
    Grid *grille,
    Joueur *joueur,
    int *delai_deplacement,
    Animation_Joueur *animation)
{
    int deplacement_x = 0;
    int deplacement_y = 0;
    int deplacement_demande = 0;

    /* Respecte le delai des déplacement (zqsd prio). */
    if (*delai_deplacement > 0) {
        (*delai_deplacement)--;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_UP) == MLV_PRESSED) {
        deplacement_y = -1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_DOWN) == MLV_PRESSED) {
        deplacement_y = 1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_LEFT) == MLV_PRESSED) {
        deplacement_x = -1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_RIGHT) == MLV_PRESSED) {
        deplacement_x = 1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_z) == MLV_PRESSED) {
        deplacement_y = -1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_s) == MLV_PRESSED) {
        deplacement_y = 1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_q) == MLV_PRESSED) {
        deplacement_x = -1;
        deplacement_demande = 1;
    } else if (MLV_get_keyboard_state(MLV_KEYBOARD_d) == MLV_PRESSED) {
        deplacement_x = 1;
        deplacement_demande = 1;
    }

    if (deplacement_demande) {
        /* Garde la position de depart pour l'animation du trajet vers la case cible. */
        animation->depart_x = joueur->p.x * TAILLE_CASE;
        animation->depart_y = joueur->p.y * TAILLE_CASE;

        if (avancer_joueur(grille, joueur, deplacement_x, deplacement_y)) {
            animation->frame = 1;
            animation->active = 1;
        }

        *delai_deplacement = DELAI_DEPLACEMENT_FRAMES;
    }
}

/**
 * @brief Affiche et traite le menu pause de la partie.
 * @param grille Grille de jeu.
 * @param joueur Joueur principale .
 * @param emplacement Emplacement de sauvegarde.
 * @param delai_deplacement Delai de deplacement a reinitialiser si necessaire.
 * @param animation Animation a arreter apres un chargement.
 * @param debut_jeu Heure de debut, decalee pour exclure la pause du timer.
 * @return 1 si le joueur demande le retour au menu principal, 0 sinon.
 */
static int gerer_pause(
    Grid *grille,
    Joueur *joueur,
    int *emplacement,
    int *delai_deplacement,
    Animation_Joueur *animation,
    time_t *debut_jeu)
{
    choix_pause action_pause;
    char *message = NULL;
    time_t debut_pause = time(NULL);
    int menu_pause_actif = 1;
    int quitter = 0;

    /* Le menu boucle jusqu'a la reprise ou au retour au menu principal. */
    while (menu_pause_actif) {
        int nouvel_emplacement;

        action_pause = afficher_menu_pause(message);

        if (action_pause == PAUSE_REPRENDRE) {
            /* La reprise ferme le menu sans modification. */
            menu_pause_actif = 0;
        } else if (action_pause == PAUSE_SAUVEGARDER) {
            /* Le message indique le resultat dans le menu suivant. */
            nouvel_emplacement = afficher_menu_sauvegarder_partie();

            if (nouvel_emplacement != 0) {
                if (sauvegarder_partie(grille, joueur, nouvel_emplacement)) {
                    *emplacement = nouvel_emplacement;
                    message = "Partie sauvegardee.";
                } else {
                    message = "Erreur: sauvegarde impossible.";
                }
            } else {
                message = "Sauvegarde annulee.";
            }
        } else if (action_pause == PAUSE_CHARGER) {
            /* Un chargement remplace l'etat actuel et annule le deplacement. */
            nouvel_emplacement =
                afficher_menu_charger_partie(grille, joueur);

            if (nouvel_emplacement != 0) {
                *emplacement = nouvel_emplacement;
                message = "Partie chargee.";
                *delai_deplacement = 0;
                animation->active = 0;
            } else {
                message = "Chargement annule.";
            }
        } else if (action_pause == PAUSE_MENU_PRINCIPAL) {
            /* Signale a la boucle principale l'arret de jeu. */
            menu_pause_actif = 0;
            quitter = 1;
        }
    }

    if (!quitter) {
        /* Exclut la pause de la duree des bombes et du chronometre pour un vrai temp de jeu */
        decaler_horloges_bombes(grille, time(NULL) - debut_pause);
        *debut_jeu += time(NULL) - debut_pause;
    }

    return quitter;
}

/**
 * @brief Met a jour les bombes et traite la mort ou la victoire.
 * @param grille Grille de jeu modifiee par les bombes et les niveaux.
 * @param joueur Joueur dont l'etat peut passer a mort ou etre reinitialise.
 * @param quitter Indicateur de fin de partie.
 * @param niveau Numero du niveau courant.
 * @param debut_jeu Heure de debut du timer du niveau.
 * @param temps_jeu Temps de jeu courant, remis a zero apres une victoire.
 * @param delai_deplacement Delai de deplacement, remis a zero apres une victoire.
 * @param animation Animation du joueur, arretee apres une victoire.
 */
static void gerer_fin_de_frame(Grid *grille, Joueur *joueur,int *quitter,int *niveau, 
    time_t *debut_jeu, int *temps_jeu, int *delai_deplacement, Animation_Joueur *animation)
{
    /* Les bombes peuvent modifier l'etat du joueur ou terminer un niveau. */
    gerer_bombes(grille, joueur);

    if (joueur->etat == JOUEUR_MORT) {
        *quitter = 1;
    } else if (verifie_tous_murs_detruit(grille)) {
        /* Reinitialise les ressources du joueur et la grille pour le niveau suivant. */
        afficher_victoire(*niveau);
        (*niveau)++;
        *debut_jeu = time(NULL);
        *temps_jeu = 0;

        init_grid(grille, 1);
        generer_niveau_aleatoire(grille);
        joueur->p.x = 1;
        joueur->p.y = 1;
        joueur->nb_bombe_active = 0;
        joueur->nb_bombe_max = MIN_BOMBS;
        joueur->nb_special_destruction = 0;
        joueur->nb_special_square = 0;
        joueur->explosion.taille_explosion = 2;
        joueur->etat = JOUEUR_VIVANT;

        *delai_deplacement = 0;
        animation->active = 0;
    }
}

/**
 * @brief Limite la cadence de rendu a environ 60 images par seconde.
 * @param debut Instant auquel le traitement de l'image a commence.
 */
static void attendre_fin_de_frame(struct timespec debut)
{
    struct timespec fin;
    long temps_ecoule;

    clock_gettime(CLOCK_REALTIME, &fin);
    temps_ecoule = (fin.tv_sec - debut.tv_sec) * 1000
        + (fin.tv_nsec - debut.tv_nsec) / 1000000;

    /* Attend le temps manquant pour maintenir une cadence proche de 60 images/s. */
    if (temps_ecoule < 16) {
        MLV_wait_milliseconds((int)(16 - temps_ecoule));
    }
}

/**
 * @brief Execute une partie jusqu'au retour au menu, a la mort ou a la limite de temps.
 *
 * Charge les ressources graphiques, orchestre le rendu et les commandes,
 * met a jour les bombes et les niveaux, puis libere les images et enregistre
 * le score en cas de defaite ou de fin du temps imparti.
 *
 * @param grille Grille de jeu modifiee pendant la partie.
 * @param joueur Joueur dont la position, les ressources et le score evoluent.
 * @param assets Ressources graphiques chargees puis liberees par la fonction.
 * @param emplacement Emplacement de sauvegarde courant.
 */
void jouer_partie(
    Grid *grille,
    Joueur *joueur,
    Assets_Grille *assets,
    int *emplacement)
{
    int quitter = 0;
    int delai_deplacement = 0;
    int temps_jeu = 0;
    int temps_termine = 0;
    int niveau = 1;
    ToucheClavier touche_p1;
    Animation_Joueur animation = {0, 0, 0, 0};
    time_t debut_jeu;
    struct timespec debut;

    /* Charge les images puis demarre le chronometre de la partie. */
    charger_assets_grille(assets);
    debut_jeu = time(NULL);

    while (!quitter) {
        clock_gettime(CLOCK_REALTIME, &debut);

        /* Dessine la grille et recupere le temps de jeu. */
        temps_jeu = afficher_frame(
            grille, joueur, assets, &animation, debut_jeu);

        /* Termine la partie si sa duree maximale est atteinte. */
        if (temps_jeu >= TEMPS_LIMITE) {
            quitter = 1;
            temps_termine = 1;
        }

        /* Recupere une touche sans lire d'evenement apres la fin du jeu. */
        if (!quitter) {
            touche_p1 = get_event();
        }

        /* Traite la pause ou les commandes normales du joueur. */
        if (!quitter && touche_p1 == ESCAPE) {
            quitter = gerer_pause(
                grille, joueur, emplacement, &delai_deplacement,
                &animation, &debut_jeu);
        } else if (!quitter) {
            gerer_action(touche_p1, grille, joueur);
            gerer_deplacement(
                grille, joueur, &delai_deplacement, &animation);
        }

        /* Met a jour les bombes et verifie la mort ou la victoire. */
        if (!quitter) {
<<<<<<< HEAD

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
=======
            gerer_fin_de_frame(
                grille, joueur, &quitter, &niveau, &debut_jeu,
                &temps_jeu, &delai_deplacement, &animation);
>>>>>>> 98c2f0b70af41dda02ed237fe579b5d87abdddb9
        }

        attendre_fin_de_frame(debut);
    }

    /* Libere les images avant de quitter la partie. */
    liberer_assets_grille(assets);

    /* Le score est conserve uniquement apres une defaite ou un timeout. */
    if (joueur->etat == JOUEUR_MORT || temps_termine == 1) {
        enregistrer_score(joueur);
    }
}
