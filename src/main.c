#include <MLV/MLV_all.h>
#include <stdio.h>
#include <stdlib.h>
#include "../include/grille.h"
#include "../include/joueur.h"
#include "../include/affichage_grille.h"
#include "../include/menu.h"

int main(){
    Grid grille;
    int lancer_jeu = 0;

    Assets_Grille assets = {NULL, NULL, NULL};

    /* cree la fenetre */
    MLV_create_window("Bomberman", "Test affichage grille", 760, 760);

    /* menu */
    if (afficher_menu()){
        lancer_jeu = 1;
    }

    if (lancer_jeu){
        
        /* initialisation de la grille */
        init_grid(&grille, 1);

        MLV_clear_window(MLV_COLOR_BLACK);

        /* charge les assets */
        charger_assets_grille(&assets);

        /* affichage de la grille */
        afficher_grille(grille, assets);

        /* actualisation de la fenetre */
        MLV_actualise_window();

        /* attendre que l'utilisateur ferme la fenetre */
        MLV_wait_mouse(NULL, NULL);

        liberer_assets_grille(&assets);
    }

    MLV_free_window();

    exit(EXIT_SUCCESS);
}