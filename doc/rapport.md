# Rapport de projet

## Simulateur de fourmilière

Projet réalisé en C++ avec SFML.

### Présentation

Nous avons développé une simulation graphique dans laquelle une colonie se déplace sur un terrain composé de cases, d'obstacles et de réserves de nourriture. Les fourmis explorent la carte, rapportent les ressources au nid et laissent des phéromones pendant leur retour. La fenêtre affiche le terrain et les principales informations sur la colonie.

Pour compiler et lancer le programme depuis la racine du dépôt :

```sh
cmake -S . -B build
cmake --build build
./build/fourmis_cpp
```

<!-- pagebreak -->

## 1. Conception

### Terrain et cases

Nous avons représenté chaque case par une classe dérivée de `Cell` : `Empty`, `Food`, `Obstacle` ou `Colony`. `Field` possède la grille, génère le terrain et gère les déplacements, les voisinages et l'extension du nid. Chaque case du nid peut accueillir 100 fourmis ; une nouvelle case est ajoutée lorsque l'occupation dépasse la moitié de la capacité totale.

La grille conserve les cases dans des `std::unique_ptr<Cell>`. La colonie possède de la même façon ses fourmis dans des `std::unique_ptr<ant::Ant>`. Les agents gardent seulement un pointeur vers leur case courante : la grille reste responsable de la durée de vie des cases.

### Fourmis et actions

`ant::Ant` contient l'état commun aux agents. Une action est affectée à chaque fourmi par l'interface `IAction`, ce qui sépare les déplacements des classes `Worker`, `Scout` et `Soldier`. `Scout` hérite de `Worker`. La reine est gérée séparément de la liste des fourmis de `Colony` et crée les nouveaux agents.

Le diagramme présente les classes principales, leurs héritages et les relations de propriété.

![Diagramme de classes du simulateur](diagramme_classe.drawio.png)

<!-- pagebreak -->

## 2. Fonctionnalités réalisées

### Terrain et colonie

La carte utilisée par le programme mesure 210 × 201 cases. Les obstacles et les réserves de nourriture sont placés aléatoirement. La colonie se trouve au centre et peut s'étendre sur une case vide voisine lorsque sa capacité devient insuffisante.

La simulation avance heure par heure. La reine produit deux fourmis par jour, tant qu'elle est vivante : 80 % d'ouvrières, 15 % de soldats et 5 % d'éclaireuses. La reine cesse de produire après dix ans simulés ; les autres fourmis meurent après deux ans. Une ration quotidienne est prélevée sur le stock de nourriture de la colonie.

### Exploration et collecte

L'éclaireuse se déplace vers une case voisine accessible et la marque comme explorée. Une ouvrière se déplace ensuite parmi les cases accessibles déjà explorées. Lorsqu'elle trouve de la nourriture, elle en prend au maximum une unité et rentre au nid. Le trajet est mémorisé ; si une étape n'est plus accessible, une recherche en largeur sur les huit cases voisines permet de calculer un nouveau chemin.

À chaque étape de l'action `ReturnToNest`, une phéromone est déposée sur la case occupée. Le terrain diffuse les phéromones quotidiennement et les fourmis peuvent privilégier les cases où leur concentration est la plus élevée.

### Interface et suivi

L'interface SFML affiche la carte, les fourmis par couleur, leur effectif, le stock de la colonie et l'état de la reine. Les touches `1` à `9` permettent de simuler de 1 à 500 heures par image. Le programme écrit les effectifs et les ressources dans `evolution.txt` ; le script Gnuplot affiche leur évolution.

<!-- pagebreak -->

## 3. Difficultés et solutions

- **Retrouver le nid :** un trajet direct peut être bloqué par un obstacle ou une case saturée. Nous mémorisons donc le chemin emprunté par l'ouvrière et recalculons un trajet avec une recherche en largeur s'il devient impraticable.
- **Créer une carte variée :** les obstacles sont placés en groupes sur des cases libres. La génération limite le nombre de tentatives afin de ne pas rester bloquée lorsque l'espace disponible manque.
- **Garder la simulation fluide :** dessiner chaque case séparément aurait entraîné de nombreux appels de rendu. La carte est dessinée avec un seul tableau de sommets SFML, et plusieurs heures peuvent être simulées avant chaque image.
- **Suivre une simulation longue :** les données sont écrites dans un fichier texte au fil de l'exécution. Gnuplot peut ainsi afficher les courbes dans une fenêtre distincte, sans interrompre la simulation.
- **Faire apparaître des pistes :** les ouvrières choisissent une case voisine en fonction de son niveau de phéromones. Le dépôt au retour et la diffusion quotidienne sont en place ; les limites de l'évaporation sont décrites plus loin.

<!-- pagebreak -->

## 4. État du projet et contributions

### Travail réalisé

Le projet comprend la génération du terrain, la gestion des cases et de la colonie, plusieurs rôles de fourmis, la collecte et le retour au nid, une interface SFML et un suivi des données avec Gnuplot. Des tests vérifient les cases, les ressources, l'extension du nid et certains déplacements.

### Répartition dans l'équipe

- **Mathéo Levallois :** conception et développement des fourmis.
- **Antoine Le Gohebel :** gestion du terrain.

L'interface, les graphiques et les tests sont présents dans le projet, mais leur répartition précise entre les membres reste à compléter par l'équipe.

<!-- pagebreak -->

## 5. Fonctionnalités à terminer et limites connues

### Déplacements des ouvrières

`WorkerMove` récupère la case précédente de l'ouvrière, mais ne l'exclut pas de la liste des déplacements possibles. L'ouvrière peut donc revenir sur la case d'où elle vient. Le test `testWorkerDoesNotBounceBetweenTwoCells` échoue actuellement sur ce comportement ; il faut corriger le déplacement puis relancer la suite de tests.

### Phéromones

Le dépôt d'une unité de phéromone pendant chaque action `ReturnToNest`. En revanche, `Field::updatePheromones` ne tient pas compte du paramètre `evaporationRate` : la quantité diminue d'une valeur fixe de 0,25 par mise à jour. La diffusion utilise le paramètre `diffusionRate`. L'évaporation reste donc à rendre cohérente avec le paramètre prévu.

### Combat et esclavagistes

Les soldats se déplacent aléatoirement parmi les cases accessibles déjà explorées. La méthode `Soldier::attack()` est vide et `Fight.cpp` ne contient pas de logique de combat. La classe `Slaver` existe et possède un comportement alimentaire, mais la simulation ne crée pas d'esclavagistes : ce rôle n'apparaît donc pas dans la simulation normale.

