# Rendu manga pour arrière-plan de manga

Ce projet sert à transformer une image en un rendu "stye manga"


## Prérequis

> S'assurer d'avoir cmake et opencv avec gtk activé

> Avoir une image dont vous voulez un rendu est un plus, nous vous avons fourni quelques images pour vous amusez


## Exécution

Pour compiler le projet, exécutez ces commandes.
```bash
cmake -S . -B build
cmake --build build
```

Pour lancer le projet, vous avez le choix :

> Utiliser le fichier run.sh
```bash
./run.sh
```
Ce fichier est utile lorsque l'on doit recompiler sans avoir à refaire les commandes
Vous pouvez simplement modifier le chemin de l'image.


> Simplement exécuter
```bash
./build/main path_to_image.extension
```


## Détails

### Pattern,

Vous trouverez une collection de trames dans ce projet :

> Des formes
- Des carrés *pattern_shape_square.hh/cpp* nom de classe = **Square**
- Des cercles *pattern_shape_circle.hh/cpp* nom de classe = **Circle**

> Des croix
- En forme de + *pattern_cross_hv.hh/cpp* nom de classe = **CrossHV**
- En forme de x *pattern_cross_diag.hh/cpp* nom de classe = **CrossDiag**

> Des lignes
- Verticale *pattern_line_vertical.hh/cpp* nom de classe = **VerticalLine**
- Horizontale *pattern_line_horizontal.hh/cpp* nom de classe = **HorizontalLine**

Ces patterns héritent tous de la classe virtuelle **Pattern** et prennent toutes deux attributs
- Une taille de motif
- Un espace de séparation

**Elles implémentent toutes les fonctions :**

> get_tones et get_tones_inverted

Ce sont les fonctions qui créent le pattern qui sera répété sur toute l'image
- Le motif de get_tones est noir sur blanc
- Le motif de get_tones_inverted est blanc sur noir

> get_pattern et get_pattern_inverted

Ces fonctions prennent en paramètre l'image passé à l'exécution pour récupérer ses dimensions.
Elles retournent une image de la même taille contenant le pattern répété sur toute la surface de l'image


### Détection de bord

Trois filtres de détection de bord ont été implémentés à l'aide d'OpenCV :

> Sobel, Laplace et Canny

Nous avons décidé d'utiliser celui de Canny car il correspondait plus au résultat que nous attendions


### Modification d'image

> posterization

C'est grâce à elle que nous pouvons décomposer l'image par couleur

> histogram_egalisation

Nous effectuons une égalisation adaptive (clhae) sur l'image que nous avons chargée en niveaux de gris 

> Les fonctions d'érosion, de dilation, d'ouverture et de fermeture

Elles ont servi à faire des tests tenter d'obtenir de meilleurs résultats avec la détection de bord

> make_patterns

C'est dans cette fonction que sont générées les trames qui seront appliquées à l'image

> make_halftone_image

Cette fonction décompose l'image post posterization pour remplacer les valeurs par des patterns


## Marge de progression

> Plus l'image est petite, moins convaincant est le rendu... En effet, les patterns et lignes remplacent des pixels.

> La détection de bords sur des grandes images ne fait pas grande différence, car nous n'avons pas réussi à épaissir les lignes.

> Devoir retourner dans le code pour changer de pattern peut vite devenir ennuyant, aussi avoir quelque chose d'intéractif est une bonne idée

## AMUSEZ VOUS

> Vous pouvez modifier les patterns utilisés et jouer avec les tailles et espaces en modifiant la fonction make_patterns