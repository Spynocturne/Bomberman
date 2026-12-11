#include <time.h>
#include "../include/partie.h"
#include "../include/affichage_partie.h"
#include "../include/commandes_partie.h"
#include "../include/controls.h"
#include "../include/gestion_pause.h"
#include "../include/gestion_score.h"
#include "../include/menu_pause.h"
#include "../include/menu_charger_partie.h"
#include "../include/menu_sauvegarder_partie.h"
#include "../include/sauvegarde.h"
#include "../include/gestion_bombe.h"
#include "../include/niveau.h"
#include "../include/gestion_victoire.h"
#include "../include/affiche_victoire.h"

int gerer_pause(Grid *grille, Joueur *joueur, int *emplacement,
    int *delai_deplacement, Animation_Joueur *animation, time_t *debut_jeu)
{
    choix_pause action_pause;
    char *message = NULL;
    time_t debut_pause = time(NULL);
    int menu_pause_actif = 1;
    int quitter = 0;

    /* le menu boucle jusqu'a la reprise ou au retour au menu principal */
    while (menu_pause_actif) {
        int nouvel_emplacement;

        action_pause = afficher_menu_pause(message);

        if (action_pause == PAUSE_REPRENDRE) {
            menu_pause_actif = 0;
        } else if (action_pause == PAUSE_SAUVEGARDER) {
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
            menu_pause_actif = 0;
            quitter = 1;
        }
    }

    /* enleve le temps de pause du chronometre et des bombes */
    if (!quitter) {
        decaler_horloges_bombes(grille, time(NULL) - debut_pause);
        *debut_jeu += time(NULL) - debut_pause;
    }

    return quitter;
}

void gerer_fin_de_frame(Grid *grille, Joueur *joueur, int *quitter,
    int *niveau, time_t *debut_jeu, int *temps_jeu,
    int *delai_deplacement, Animation_Joueur *animation)
{
    /* met a jour les bombes */
    gerer_bombes(grille, joueur);

    if (joueur->etat == JOUEUR_MORT) {
        *quitter = 1;
    } else if (verifie_tous_murs_detruit(grille)) {
        /* affiche la victoire et passe au niveau suivant */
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

/* traite les evenements et met a jour une image du jeu */
void traiter_image(Grid *grille, Joueur *joueur, Assets_Grille *assets,
    int *emplacement, int *quitter_partie, int *delai_deplacement,
    Animation_Joueur *animation, time_t *debut_jeu,
    int *temps_jeu, int *temps_termine, int *niveau)
{
    ToucheClavier touche_p1;

    /* affiche l'image courante */
    *temps_jeu = afficher_frame(
        grille, joueur, assets, animation, *debut_jeu);

    /* termine la partie si sa duree maximale est atteinte */
    if (*temps_jeu >= TEMPS_LIMITE) {
        *quitter_partie = 1;
        *temps_termine = 1;
    }

    /* recupere une touche */
    if (!*quitter_partie) {
        touche_p1 = get_event();
    }

    /* traite la pause ou les commandes du joueur */
    if (!*quitter_partie && touche_p1 == ESCAPE) {
        *quitter_partie = gerer_pause(
            grille, joueur, emplacement, delai_deplacement,
            animation, debut_jeu);
    } else if (!*quitter_partie) {
        gerer_action(touche_p1, grille, joueur);
        gerer_deplacement(
            grille, joueur, delai_deplacement, animation);
    }

    /* met a jour les bombes et verifie la mort ou la victoire */
    if (!*quitter_partie) {

        gerer_bombes(grille, joueur);

        /* verification de la mort du joueur */
        if (joueur->etat == JOUEUR_MORT) {
            *quitter_partie = 1;
        }

        /* verification de la victoire */
        else if (verifie_tous_murs_detruit(grille)) {

            /* affichage de l'ecran de victoire */
            afficher_victoire(*niveau);

            /* passage au niveau suivant */
            (*niveau)++;

            /* remise a zero du timer */
            *debut_jeu = time(NULL);
            *temps_jeu = 0;

            /* reinitialisation de la grille */
            init_grid(grille, 1);

            /* nouvelle generation aleatoire */
            generer_niveau_aleatoire(grille);

            /* repositionnement du joueur */
            joueur->p.x = 1;
            joueur->p.y = 1;

            /* remise a zero des bombes actives */
            joueur->nb_bombe_active = 0;
            joueur->nb_bombe_max = MIN_BOMBS;
            joueur->nb_special_destruction = 0;
            joueur->nb_special_square = 0;
            joueur->explosion.taille_explosion = 2;

            /* le joueur reste vivant */
            joueur->etat = JOUEUR_VIVANT;

            /* reinitialisation du deplacement */
            *delai_deplacement = 0;
        }

        gerer_fin_de_frame(
            grille, joueur, quitter_partie, niveau, debut_jeu,
            temps_jeu, delai_deplacement, animation);
    }
}