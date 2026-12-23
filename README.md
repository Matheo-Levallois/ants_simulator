# Simulateur de fourmilière

Simulation graphique d'une colonie de fourmis en C++. Le terrain
est composé de cases, d'obstacles et de réserves de nourriture. La simulation
affiche les fourmis, l'état de la colonie et l'évolution de ses ressources.
Nous avons utilisé Copilot pour la relecture du rapport.

## Prérequis

- CMake 3.10 ou supérieur
- Un compilateur C++17 (GCC ou Clang)
- SFML 2.5 ou supérieur
- Gnuplot, facultatif pour afficher les graphiques d'évolution

Sur Debian ou Ubuntu :

```sh
sudo apt install build-essential cmake libsfml-dev
# Facultatif : graphique de population et de nourriture
sudo apt install gnuplot
```

## Compiler et lancer

Exécutez ces commandes depuis la racine du dépôt :

```sh
cmake -S . -B build
cmake --build build
./build/fourmis_cpp
```

Lancer depuis la racine permet au programme de trouver `assets/arial.ttf`.
Fermez la fenêtre pour arrêter la simulation.

## Utilisation

Les touches `1` à `9` règlent le nombre d'heures simulées par image :
`1`, `2`, `5`, `10`, `25`, `50`, `100`, `250` ou `500`.
La carte représente un terrain de 210 × 201 cases ; le panneau latéral affiche
la population, le stock de nourriture et l'état de la reine.

Au démarrage, le programme crée ou remplace `evolution.txt` dans le dossier
courant. Pour visualiser les courbes en direct, lancez dans un second terminal,
depuis la racine du dépôt :

```sh
gnuplot -persist evolution.gnuplot
```

## Tests

```sh
ctest --test-dir build --output-on-failure
```

Une assertion du test de déplacement des ouvrières est actuellement connue
comme défaillante ; le détail figure dans le [rapport de projet](doc/rapport.pdf).

## Rapport

Le [rapport de projet](doc/rapport.pdf) présente la conception, l'avancement,
les contributions, les difficultés et les limitations connues.
