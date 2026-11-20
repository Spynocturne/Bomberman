#include <MLV/MLV_all.h>
#include "../include/menu.h"

int afficher_menu(){
    /* recupere les coordonnees du clique de la souris */
    int x,y, cliquer = 0; /* par defaut le joueur n'a pas cliquer sur le bouton */

    /* creation de la fenetre */
    MLV_create_window("Menu", "Menu", 760, 760);

    /* affichage du menu */
    MLV_clear_window(MLV_COLOR_BLACK);

    /* Titre du jeu */
    
    MLV_draw_text(250, 250, "BOMBERMAN", MLV_COLOR_GOLD);

    /* Bouton jouer */

    MLV_draw_filled_rectangle(380, 380, 200, 100, MLV_COLOR_FIREBRICK);

    MLV_draw_text(380, 380, "JOUER", MLV_COLOR_WHITE);

    MLV_actualise_window();

    /* attend le clic */
    MLV_wait_mouse(&x, &y);

    if ((x >= 380 && x <= 580) && (y >= 380 && y <= 480)){
        cliquer = 1;
    }
    return cliquer; 
}


    
    
    
    