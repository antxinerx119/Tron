# TRON

Moteur de jeu 3D en C++ avec Direct3D 11, accompagné d'un prototype de jeu de tir spatial à la première personne.

Cahier des charges : [TRON.pdf](TRON.pdf)

## Objectifs

- Rendu de maillages procéduraux avec Direct3D.
- Système d'entités et de composants.
- Gestionnaire et machine à états.
- Transformations, caméras, contrôles clavier et souris.
- Collisions simples, partitionnement spatial et élimination des objets non visibles.
- Interface utilisateur, particules et shaders.
- Gestion du temps permettant des ralentis en jeu.

Le moteur devra être compilé sous forme de bibliothèque dynamique.

## Prototype attendu

- Niveau procédural complet.
- Apparition d'ennemis et obstacles à viser.
- Score affiché pendant la partie.
- Écran de démarrage ou menu.
- Post-traitement de la saturation, de la luminosité et du contraste.
- Gameplay proposant un challenge progressif.

## État actuel

- Obstacles procéduraux bleus qui bloquent les tirs.
- Ennemis rouges qui apparaissent par vagues et avancent vers le joueur.
- Tir depuis le viseur avec détection de la cible touchée.
- HUD avec viseur, score, compteur d'ennemis.
- Écrans de démarrage, menu, victoire et défaite reliés à la partie.
- Post-traitement actif sur la saturation, la luminosité et le contraste.
- Victoire après trois vagues et défaite si un ennemi atteint le joueur.
- Difficulté progressive sur le nombre, la vitesse et l'apparition des ennemis.

## Contributions

- Nelson Deschamps (`nelson`, `nelson-deschamps`) : structure initiale du dépôt et création des fichiers de documentation vides.
- Olivier Portal (`olivier-portal`) : composants UI, menus, HUD, score, génération de niveau, vagues, difficulté et shader de post-traitement.
- Antoine (`antxinerx119`) : `README` actuel, règles du `.gitignore`, rendu Direct3D 11, caméra, contrôles, démo jouable, configuration CMake et intégration des branches.
- Mehdi (' Mehdichoucha ') : module Math + ECS complet du moteur TRON, une bibliothèque de calcul 3D et un système d'entités-composants

## Compilation

```powershell
cmake -S . -B build
cmake --build build --config Debug
.\build\Debug\TronDemo.exe
```

La compilation génère `TronEngine.dll` et `TronDemo.exe` dans `build/Debug`.

## Commandes de la démonstration

- `ZQSD` : déplacer la caméra.
- Mouvement de la souris : orienter la caméra.
- Clic gauche : tirer dans la direction du viseur ou utiliser les menus.
- `R` : recommencer immédiatement.
- `Échap` : quitter.

## Structure

```text
Engine/UI/   Composants d'interface
Game/Gameplay/ Boucle de jeu, caméra, tirs et ennemis
Game/Level/  Génération de niveau et vagues
Game/Menu/   États du jeu, menus et HUD
Shaders/     Shaders HLSL
Direct3D.cpp Fenêtre, entrée Windows et rendu Direct3D 11
```
