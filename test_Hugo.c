
typedef enum {
    TERRAIN_EMPTY,                 /* Case vide */
    TERRAIN_WALL_INDESTRUCTIBLE,   /* Mur incassable */
    TERRAIN_WALL_CRACKED,          /* Mur destructible */
    TERRAIN_WALL_REINFORCED,       /* Mur renforcé - Explosion -> TERRAIN_WALL_CRACKED */
    TERRAIN_WALL_EXPLOSIVE,        /* Mur explosif - Explose comme une bombe si touché par une explosion */
    TERRAIN_RUBBLE                 /* Débris de mur, marche comme une case vide */
} TerrainType;


typedef enum {
    BONUS_NONE,                    /* Aucun bonus */
    BONUS_MORE_BOMBS,              /* Augmente le nombre de bombes que le joueur peut poser */
    BONUS_MORE_EXPLOSION,          /* Augmente la portée des explosions du joueur */
    BONUS_INVINCIBLE,              /* Invincibilité temporaire */
    BONUS_SPECIAL_DESTRUCTION,     /* Explosion non limitée par les murs */
    BONUS_SPECIAL_SQUARE            /* Explosion en carré */
} BonusType;

typedef struct {
    TerrainType terrain;       /* Type de terrain de la case */
    BonusType bonus;           /* Bonus présent sur la case */

    int joueur_id;              /* Identifiant du joueur présent sur la case, -1 si aucun */
    int bombe_id;               /* Identifiant de la bombe présente sur la case, -1 si aucune */
    int explosion_timer;        /* Temps restant avant disparition de l'explosion */
} Cell;



#include <stdio.h>
#include <stdlib.h>
int main() {
    int i, j;
    for(i = 0; i<10; i++){
        for(j = 0;j<10; j++){
            printf("[%d]",i );
        }
        printf("\n");
    }
}

[0][0][0][0][0][0][0][0][0][0]
[1][1][1][1][1][1][1][1][1][1]
[2][2][2][2][2][2][2][2][2][2]
[3][3][3][3][3][3][3][3][3][3]
[4][4][4][4][4][4][4][4][4][4]
[5][5][5][5][5][5][5][5][5][5]
[6][6][6][6][6][6][6][6][6][6]
[7][7][7][7][7][7][7][7][7][7]
[8][8][8][8][8][8][8][8][8][8]
[9][9][9][9][9][9][9][9][9][9]