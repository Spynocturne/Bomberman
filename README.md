# Projet Bomberman - L2 Informatique

Ce projet est une implémentation du jeu Bomberman en langage C, utilisant la bibliothèque graphique MLV.

# Lancer le projet 
Pour lancer le projet aller dans le dossier courant Bomberman a l'aide de la commande : " cd "
Une fois a l'intérieur taper " make " dans le terminal pour generer l'executable (le jeu).
Enfin entrez la commande " ./Bomberamn "
Il ne me reste plus qu'à vous souhaitez une bonne partie.

# Bombes et bonus

- **ZQSD** ou **Fléche du clavier** : pour ce déplacer.
- **Espace** : poser une bombe classique.
- **B** : poser une bombe puissante (si le joueur en possède une) ; traverse les mur detructibles et les renforcee.
- **N** : poser une bombe carrée (si le joueur en possède une) ; l'explosion couvre une zone carrée de portée égale à celle du joueur.
- Lorsqu'un mur destructible est détruit, il a **30 % de chances** de laisser un bonus. Le joueur le récupère en marchant dessus.
- **Échap** ouvre le menu de pause : reprendre, sauvegarder, charger la sauvegarde ou retourner au menu principal.

# Sauvegardes et chargement

Le jeu dispose de 4 emplacements de sauvegarde.

Chaque emplacement permet de conserver une partie différente.

Les quatre fichiers de sauvegarde sont définis dans sauvegarde.h :

FICHIER_SAUVEGARDE_1
FICHIER_SAUVEGARDE_2
FICHIER_SAUVEGARDE_3
FICHIER_SAUVEGARDE_4

# Structure des fichiers de sauvegarde

Les sauvegardes sont enregistrées dans des fichiers texte et chaque fichier contient les informations suivantes :

La date de la sauvegarde
Les dimensions de la grille et ses bordures
Les informations du joueur
son identifiant
sa position
son nombre de bombes actives et son nombre maximum de bombes
ses capacités spéciales
la taille de ses explosions
son état
son score

Les informations de chaque case de la grille :

le type de terrain
le bonus présent
l'identifiant du joueur présent
le temps d'explosion
les informations de la bombe éventuelle : propriétaire, date de placement, état, type, taille d'explosion et touche.

# Score

Le joueur gagne 100 points à chaque fois et le score total est conservé pendant la partie et enregistré dans le fichier de sauvegarde.
