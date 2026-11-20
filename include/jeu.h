#ifndef JEU_H
#define JEU_H
/*permet de gérer les différents aspects du jeu, quand il se finit, qui est le gagnant etc */
typedef enum {
    JEU_EN_COURS,
    JEU_TERMINE,
    JEU_GAGNE,
    JEU_PERDU,
    JEU_PAUSE,
} JeuEtat;

/*ce qui se passe en temps réel dans le jeu */
typedef struct {
    int temps; /* le chronomètre de la partie */
    int niveau; /* le niveau courant de la partie */
    int score; /* le score du joueur */
    JeuEtat etat; /* l'état du jeu */
} Jeu;


#endif