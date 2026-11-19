#include <MLV/MLV_all.h>
#include <stdio.h>
#include <stdlib.h>
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/affichage_grille.h"

int main(){
    Grid grille;

    /* cree la fenetre */
    MLV_create_window("Bomberman", "Test affichage grille", 800, 800);

    /* initialisation de la grille */
    init_grid(&grille, 1);

    /* affichage de la grille */
    afficher_grille(grille);

    /* actualisation de la fenetre */
    MLV_actualise_window();

    /* attendre que l'utilisateur ferme la fenetre */
    MLV_wait_mouse(NULL, NULL);

    MLV_free_window();

    exit(EXIT_SUCCESS);
}