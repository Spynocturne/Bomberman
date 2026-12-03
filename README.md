# Projet Bomberman - L2 Informatique

Ce projet est une implémentation du jeu Bomberman en langage C, utilisant la bibliothèque graphique MLV.

## Bombes et bonus

- **Espace** : poser une bombe classique.
- **B** : poser une bombe puissante (si le joueur en possède une) ; son souffle traverse les murs destructibles.
- **N** : poser une bombe carrée (si le joueur en possède une) ; son souffle couvre une zone carrée de portée égale à celle du joueur.
- Lorsqu'un mur destructible est détruit, il a **30 % de chances** de laisser un bonus. Le joueur le récupère en marchant dessus.
- **Échap** ouvre le menu de pause : reprendre, sauvegarder, charger la sauvegarde ou retourner au menu principal. La sauvegarde unique est écrite dans `sauvegarde.dat` à la racine du jeu.
