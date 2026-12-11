#include <MLV/MLV_all.h>
#include <time.h>
#include "../include/affichage_partie.h"
#include "../include/gestion_score.h"
#include "../include/temp.h"

#define ANIMATION_DEPLACEMENT_FRAMES 8

int afficher_frame(Grid *grille, Joueur *joueur, Assets_Grille *assets, Animation_Joueur *animation, time_t debut_jeu){
    int joueur_x, joueur_y, temps_jeu;

    /* affiche la grille */
    MLV_clear_window(MLV_COLOR_BLACK);
    afficher_grille(*grille, *assets);

    /* calcule la position du joueur pendant le deplacement */
    if (animation->active) {
        joueur_x = animation->depart_x + (joueur->p.x * TAILLE_CASE - animation->depart_x) * animation->frame / ANIMATION_DEPLACEMENT_FRAMES;

        joueur_y = animation->depart_y + (joueur->p.y * TAILLE_CASE - animation->depart_y) * animation->frame / ANIMATION_DEPLACEMENT_FRAMES;
    }
    else {
        joueur_x = joueur->p.x * TAILLE_CASE;
        joueur_y = joueur->p.y * TAILLE_CASE;
    }

    afficher_joueur(*assets, joueur_x, joueur_y);

    /* fait avancer l'animation */
    if (animation->active) {
        animation->frame++;
        if (animation->frame > ANIMATION_DEPLACEMENT_FRAMES){
            animation->active = 0;
        }
    }

    /* affiche le score et le temps */
    afficher_score_joueur(joueur->score);
    temps_jeu = (int)difftime(time(NULL), debut_jeu);
    afficher_timer(temps_jeu);
    MLV_actualise_window();

    return temps_jeu;
}

/* attend pour garder environ 60 images par seconde */
void attendre_fin_de_frame(struct timespec debut, struct timespec fin)
{
    long temps_ecoule;

    temps_ecoule = (fin.tv_sec - debut.tv_sec) * 1000 + (fin.tv_nsec - debut.tv_nsec) / 1000000;

    if (temps_ecoule < 16){
        MLV_wait_milliseconds((int)(16 - temps_ecoule));
    }
}