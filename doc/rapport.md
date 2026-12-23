# Rapport de projet

## Simulateur de fourmilière

Projet C++17 — application graphique de simulation d'une colonie de fourmis

### Présentation

Le programme simule une colonie : les fourmis se déplacent, explorent des cases et certaines récoltent de la nourriture qu'elles rapportent au nid. Une interface SFML affiche la carte, les agents et les principaux indicateurs. Un fichier de données peut être suivi en direct avec Gnuplot.

Ce rapport décrit l'implémentation présente dans le dépôt. Les éléments qui ne sont pas attestés par le code ou par les informations communiquées sont signalés comme non documentés, plutôt que supposés.

### Démarrage rapide

Depuis la racine du dépôt : `cmake -S . -B build`, puis `cmake --build build` et `./build/fourmis_cpp`. SFML 2.5 ou ultérieure est requise. Les instructions complètes figurent dans le README.

<!-- pagebreak -->

## 1. Choix de conception

### Terrain et cases

`Cell` définit l'interface polymorphe commune des cases : position, capacité, exploration et phéromones. `Empty`, `Food`, `Obstacle` et `Colony` spécialisent cette abstraction. Le terrain `Field` possède la grille de cases avec des `std::unique_ptr<Cell>` ; il centralise le placement des ressources et obstacles, les voisinages, les déplacements et la croissance du nid. Une extension du nid est implémentée dans `Field.cpp`.

La colonie possède ses fourmis avec des `std::unique_ptr<ant::Ant>`. Les pointeurs de case conservés par les fourmis et par `Field` sont non propriétaires : ils désignent les objets détenus par la grille. Ce choix évite de dupliquer la propriété des cases et des agents.

### Fourmis et comportements

`ant::Ant` regroupe l'état commun d'une fourmi et délègue son action courante à une interface `IAction`. Les actions (`BabyMove`, `WorkerMove`, `ScoutMove`, `SoldierMove`, `ReturnToNest`) séparent les comportements de la classe de données de l'agent. `Scout` spécialise `Worker`; `Queen`, `Soldier` et `Slaver` sont définies séparément. La reine produit les agents et n'est pas stockée dans la liste des fourmis de `Colony`.

### Diagramme disponible

Le dépôt contient le diagramme conceptuel ci-dessous. Il illustre les grandes familles de cases et d'agents ; il ne représente pas toutes les actions ni tous les détails du code actuel.

![Diagramme de classes actualisé](diagramme_classe.drawio.png)


<!-- pagebreak -->

## 2. Fonctionnalités réalisées

### Monde et simulation

Au lancement, le terrain mesure 210 × 201 cases. La colonie commence au centre ; le générateur place des blocs d'obstacles et des réserves de nourriture. Une case de nid a une capacité de 100 fourmis. Quand l'occupation dépasse la moitié de la capacité totale du nid, `Field` tente d'ajouter une case de colonie vide adjacente.

La simulation avance par heures. La reine et les fourmis sont nourries une fois par jour ; les fourmis vieillissent et sont retirées à la fin de leur durée de vie. Tant qu'elle est présente, la reine crée deux agents par jour, avec une répartition de 80 % d'ouvrières, 15 % de soldats et 5 % d'éclaireuses. Les ouvrières et éclaireuses peuvent prendre une unité de nourriture et retourner au nid. Le trajet de retour est recalculé par recherche en largeur (BFS) lorsque le chemin mémorisé n'est plus praticable.

### Interface et suivi

La fenêtre SFML dessine la carte, les fourmis par rôle et un panneau d'information. Les touches `1` à `9` changent le nombre d'heures simulées à chaque image, de 1 à 500. Le terrain est dessiné en un lot de sommets, dont les couleurs sont actualisées à chaque image.

Le programme écrit une ligne par heure dans `evolution.txt` : heure, effectif total et par rôle, stock de la colonie et nourriture découverte. Le script `evolution.gnuplot` actualise deux graphiques en direct dans une fenêtre Gnuplot séparée.

<!-- pagebreak -->

## 3. Difficultés rencontrées et solutions visibles dans le code

- **Déplacements et retours au nid.** Les chemins peuvent rencontrer des obstacles ou des cases devenues inaccessibles. Le retour utilise une recherche en largeur sur les huit voisins et mémorise la route dans l'ouvrière ; un test couvre un trajet simple. La prévention des allers-retours pendant l'exploration reste toutefois incomplète (voir les limitations).
- **Génération du terrain.** Le placement aléatoire doit éviter de remplacer des cases déjà occupées et ne doit pas boucler sans fin. La génération construit des blocs de taille bornée, vérifie les cases libres et impose des limites de tentatives.
- **Capacité et ressources.** Les cases limitent le nombre de fourmis ; les réserves et stocks refusent les quantités négatives ou plafonnent les prélèvements disponibles. La propriété exclusive par pointeurs intelligents réduit les risques de libération multiple des agents et des cases.
- **Vitesse de simulation et rendu.** La vitesse correspond à plusieurs pas horaires avant un rendu, plutôt qu'à une accélération artificielle de l'horloge. La carte est dessinée dans un tableau de sommets SFML, ce qui évite un appel de dessin distinct pour chaque case.
- **Suivi de l'évolution.** Les valeurs sont écrites au fil de la simulation dans un fichier texte à colonnes, que Gnuplot relit périodiquement. Cela permet un suivi indépendant de la fenêtre du simulateur.

<!-- pagebreak -->

## 4. État d'avancement et contributions

### Parties réalisées

- Modèle du terrain et des cases, génération des obstacles et de la nourriture, gestion du nid.
- Agents de plusieurs rôles, actions de déplacement, collecte et retour au nid.
- Interface SFML, indicateurs de simulation, enregistrement des données et script de graphiques.
- Tests automatisés ciblant les cases, les ressources, l'extension de colonie et quelques déplacements.

### Répartition

- **Mathéo Levallois :** conception des fourmis. L'historique du dépôt montre également des modifications sur l'éclaireuse, les déplacements et la collecte de nourriture.
- **Antoine Le Gohebel :** gestion du terrain, selon l'attribution communiquée. L'historique lui associe également des changements sur l'interface, les indicateurs, l'alimentation et le suivi Gnuplot.

### Aides extérieures et contenus intégrés

Les personnes ou documentations consultées n'ont pas été précisées au moment de la rédaction. Aucun extrait de code externe n'a été identifié dans les fichiers consultés ; cela ne permet pas d'affirmer qu'aucun code n'a été repris. Le projet dépend de SFML et de Gnuplot, mais leur présence ne permet pas de déterminer quelles documentations ont été consultées. L'origine et les conditions de redistribution de `assets/arial.ttf` ne sont pas documentées et restent à vérifier.

<!-- pagebreak -->

## 5. Limitations, bugs connus et travail restant

### Défaut reproduit par les tests

La compilation CMake réussit, mais `ctest --test-dir build --output-on-failure` échoue actuellement dans `testWorkerDoesNotBounceBetweenTwoCells` : l'ouvrière se déplace vers la case précédente alors que le test attend qu'elle y reste. `WorkerMove` récupère bien la case précédente, mais ne l'exclut pas des déplacements possibles. Le comportement et le test doivent être réconciliés et validés.

### Fonctionnalités incomplètes

- `Slaver` est défini mais n'est pas créé. Le fichier `Fight.cpp` ne contient pas de logique de combat ; les soldats se déplacent aléatoirement parmi les cases accessibles déjà explorées.
- Pendant chaque exécution de `ReturnToNest`, une unité de phéromone est ajoutée à la case actuellement occupée. Le terrain diffuse et atténue ensuite les phéromones quotidiennement. Ce modèle reste simple : les ouvrières choisissent une case voisine présentant le niveau le plus fort, sans paramètres de dépôt configurables.
- Le diagramme fourni est conceptuel et ne reflète pas exactement les classes d'action et les relations actuelles ; il gagnerait à être actualisé.
- Les tests couvrent surtout les cases et quelques déplacements ; les scénarios complets de simulation, l'interface et les combats ne sont pas testés.
- Le terrain et les rôles sont définis dans le code, sans interface de configuration ni graine de hasard contrôlable pour reproduire une partie.

### Vérification effectuée

Dans l'environnement de rédaction, la configuration CMake et la compilation des cibles `fourmis_cpp` et `test_cells` réussissent avec SFML 2.5.1. Le test CTest mentionné ci-dessus échoue sur l'assertion de déplacement ; les autres résultats ne doivent donc pas être présentés comme une suite entièrement verte.

### À faire en priorité

Corriger et retester le déplacement des ouvrières ; vérifier le comportement du dépôt et du suivi des phéromones ; décider si les rôles de soldat/esclavagiste doivent être rendus pleinement fonctionnels ; actualiser le diagramme et compléter les tests de comportement. Ajouter les sources d'aide et la provenance de la police après confirmation par le groupe.
