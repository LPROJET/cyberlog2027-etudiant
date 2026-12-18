# Guide : Visual Studio 2022 avec un projet CMake

## 1. Installation (une fois)
Dans *Visual Studio Installer*, charge de travail **Développement Desktop en C++**, avec le composant **Outils CMake C++ pour Windows**.

## 2. Ouvrir le projet
D'abord **cloner en console** (`git clone https://github.com/LPROJET/cyberlog2027-g23b.git`), puis *Fichier → Ouvrir → Dossier…* et choisir le dossier cloné. Visual Studio repère `CMakeLists.txt` et génère la configuration. La fenêtre **Sortie** (liste *CMake*) montre la progression ; la première fois, c'est un peu long.

## 3. Compiler, lancer, tester
| Action | Où |
|---|---|
| Choisir *x64-Debug* ou *x64-Release* | liste déroulante en haut de la fenêtre |
| Compiler tout | *Générer → Tout générer* |
| Choisir le programme à lancer | liste *Élément de démarrage* : `cyberlog.exe`, `tests_unitaires.exe`, `banc_essai.exe`, `serveur.exe`, `serveur_sans_mutex.exe`… |
| Lancer sans débogueur / avec | `Ctrl+F5` / `F5` |
| Voir les tests | *Test → Explorateur de tests* (le test `tests_unitaires` est découvert par CTest) ; ou lancer `tests_unitaires.exe` et lire la liste `[  OK  ]` / `[ECHEC ]` |
| Reconfigurer si un fichier n'est pas pris en compte | *Projet → Configurer le cache* |

## 4. Passer des arguments au programme
*Projet → Paramètres de débogage et de lancement pour cyberlog* ouvre `launch.vs.json`. Ajouter :
```json
{ "version": "0.2.1", "configurations": [ {
    "type": "default", "project": "CMakeLists.txt",
    "projectTarget": "cyberlog.exe (cyberlog.exe)", "name": "cyberlog exemple",
    "args": [ "${workspaceRoot}\\data\\exemple.log" ] } ] }
```
(Si le nom de la cible diffère, choisissez-le dans la liste proposée par Visual Studio.) Autre solution : ouvrir un terminal (*Affichage → Terminal*) et taper `out\build\x64-Release\cyberlog.exe data\exemple.log`.

## 5. Déboguer
1. Cliquer dans la marge à gauche d'une ligne : un **point d'arrêt** rouge.
2. `F5` : le programme s'arrête sur la ligne. Fenêtres **Variables locales** et **Espion** : valeurs des variables.
3. `F10` : ligne suivante ; `F11` : entrer dans la fonction ; `Maj+F5` : arrêter.
Exercice : point d'arrêt dans `lireLigne`, ligne `1767254405;203.0.113.7;root;LOGIN;FAIL` : que contient `champs` ?

## 6. Debug ou Release ?
| | Debug | Release |
|---|---|---|
| Optimisations | non | oui |
| Vitesse | lent (parfois 10 à 50 fois) | rapide |
| Usage | chercher un bug | **mesurer la performance**, livrer |

## 7. Problèmes courants
| Symptôme | Piste |
|---|---|
| Erreur `LNK2019` | fonction déclarée mais jamais définie : l'avez-vous écrite ? |
| Le fichier de test n'est pas lancé | il n'est pas sur votre branche (`git branch`) : changez de branche, puis *Projet → Supprimer le cache et reconfigurer* |
| `Cannot open file data/...` | programme lancé depuis un autre dossier : utiliser un chemin complet |
| Caractères accentués illisibles à l'écran | normal : les sorties du programme n'ont volontairement pas d'accent |

## 8. Git
Tout Git se fait **en console** (*Affichage → Terminal*). Voir `guide-git-github.md`.
