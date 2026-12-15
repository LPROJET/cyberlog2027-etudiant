# Guide détaillé : l'intégration continue (CI) avec GitHub Actions

## 1. Pourquoi une intégration continue ?

Sans CI : « chez moi ça marche ». Avec CI, **à chaque modification**, un ordinateur neutre, propre et identique pour tous :

1. récupère le code ;
2. le compile (sous Linux **et** sous Windows) ;
3. lance tous les tests ;
4. dit **vert** (tout va bien) ou **rouge** (quelque chose est cassé), avec le détail.

Bénéfices pour le projet : on détecte un problème dans les minutes qui suivent (et non la veille du rendu), la branche `main` reste toujours saine, la relecture d'une PR commence par un fait objectif (coche verte ou croix rouge).

- **CI** (*Continuous Integration*) : compiler et tester automatiquement à chaque modification.
- **CD** (*Continuous Delivery / Deployment*) : produire automatiquement la livraison (ici une Release avec l'exécutable).

```
 git push / PR  ->  GitHub déclenche le workflow  ->  machine virtuelle neuve
                                                       1. checkout (récupérer le code)
                                                       2. cmake (configurer)
                                                       3. build (compiler)
                                                       4. ctest (tests)  -> vert ou rouge
                                                       5. (Linux) banc d'essai + artefacts
```

## 2. Vocabulaire

| Mot | Sens |
|---|---|
| **Workflow** | un fichier YAML dans `.github/workflows/` qui décrit la recette |
| **Déclencheur** (*trigger*, `on:`) | ce qui lance le workflow : un push, une pull request, une étiquette |
| **Job** | un ensemble d'étapes exécutées sur une même machine |
| **Step** | une étape : une commande (`run:`) ou une action réutilisable (`uses:`) |
| **Runner** | la machine virtuelle qui exécute le job (`ubuntu-latest`, `windows-latest`) |
| **Matrice** (`matrix`) | le même job répété sur plusieurs systèmes |
| **Artefact** | un fichier conservé à la fin du job (résultats, exécutable) |

## 3. Lire `ci.yml` ligne par ligne

```yaml
name: CI                                  # nom affiché dans l'onglet Actions
on:
  push:
    branches: [ main ]                    # se déclenche quand on pousse sur main...
  pull_request:                           # ...et à chaque pull request
jobs:
  construire-et-tester:                   # nom du job (apparaît dans les vérifications de la PR)
    strategy:
      matrix:
        os: [ubuntu-latest, windows-latest]   # deux machines : une Linux, une Windows
    runs-on: ${{ matrix.os }}             # le job tourne sur chacune
    steps:
      - uses: actions/checkout@v4         # récupère le code du dépôt
      - run: cmake -S . -B build -DCMAKE_BUILD_TYPE=Release     # prépare la compilation
      - run: cmake --build build --config Release               # compile
      - run: ctest --test-dir build -C Release --output-on-failure   # lance les tests
```

Points à comprendre :

- `-C Release` / `--config Release` : sous Windows (Visual Studio) la configuration se choisit à la compilation ; si on l'oublie, `ctest` répond *No tests were found*.
- **Une étape qui retourne un code d'erreur fait échouer tout le job.** C'est pour cela que `tests_unitaires` retourne `1` quand un test échoue.
- **Un test « en attente » n'est ni vert ni rouge** : il ne fait pas échouer la CI (code `0`). Le tag de livraison `vX.Y.Z` lance `release.yml`, qui configure `-DTESTS_STRICTS=ON` : `tests_unitaires --strict` retourne alors `2` s'il reste un test en attente, et la release n'est pas publiée.
- `fail-fast: false` : si le job Linux échoue, le job Windows va quand même au bout. On voit les deux résultats.
- `if: runner.os == 'Linux'` limite une étape à Linux (benchmark, artefacts) : les chemins des exécutables diffèrent sous Windows (`build/Release/...`).

## 4. Où voir le résultat ?

1. Sur la **pull request** : en bas, la liste des vérifications avec ✔ ou ✘. Cliquer sur *Details*.
2. Onglet **Actions** du dépôt : toutes les exécutions, par workflow.
3. Dans une exécution : cliquer sur le job → déplier chaque étape → lire le **journal** (la première ligne rouge est le plus souvent la bonne).
4. En bas de la page d'une exécution : section **Artifacts** pour télécharger `resultats`.

## 5. Exercices guidés

| N° | Exercice | Ce qu'on observe |
|---|---|---|
| CI-1 | Ouvrir une PR depuis une branche qui passe les tests | 2 coches vertes (Linux et Windows) |
| CI-2 | Changer volontairement la valeur attendue dans un test, pousser | croix rouge ; lire le message `ECHEC ... vaut ... au lieu de ...` dans le journal |
| CI-3 | Corriger le test, pousser | la PR repasse au vert **toute seule** |
| CI-4 | Introduire une faute de syntaxe | l'étape *Compiler* échoue : lire l'erreur du compilateur |
| CI-5 | Rendre vrai en local mais faux en CI : oublier de `git add` un fichier de `data/` | les tests de fichier échouent en CI : *Je n'ai pas commité tous mes fichiers* |
| CI-6 | Activer l'étape *Banc d'essai* (bonus, US-09) | un fichier `banc_essai.txt` dans les artefacts |
| CI-8 | Lire la dernière ligne du journal des tests sur `main` | `47 tests, 0 en echec, 38 en attente` : la CI est **verte** alors que des tests restent à écrire |
| CI-9 | Supprimer la ligne `EN_ATTENTE` d'un test de votre story, pousser sans écrire le code | croix rouge : le test est maintenant actif et il échoue |

### Exercice CI-7 : lire un journal rouge (extrait réel)

Voici l'extrait d'un journal de l'étape *Lancer les tests*, obtenu en cassant volontairement deux tests (Release, Linux). Répondez **avant** de lire la solution.

```
Test project /…/build
    Start 1: tests_unitaires
1/1 Test #1: tests_unitaires ..................***Failed    0.30 sec
[ RUN  ] Arguments.SeulLeFichier
    ECHEC tests/test_arguments.cpp:14 : o.fichier vaut data/exemple.log au lieu de data/autre.log
[ECHEC ] Arguments.SeulLeFichier
[ RUN  ] Journal.TropPeuDeChamps
    ECHEC tests/test_journal.cpp:19 : attendu vrai : lireLigne("1767225600;192.168.1.10;alice", e)
[ECHEC ] Journal.TropPeuDeChamps
79 tests, 2 en echec, 0 en attente

0% tests passed, 1 tests failed out of 1
The following tests FAILED:
	  1 - tests_unitaires (Failed)
```

1. Combien de tests ont échoué, sur combien ?
2. Dans quels fichiers et à quelles lignes ?
3. Pour le premier échec : quelle valeur le programme a-t-il produite, et laquelle le test attendait-il ?
4. Pourquoi ctest dit-il « 1 tests failed out of 1 » alors que 2 tests ont échoué ?
5. Quelle est la première chose à faire pour corriger ?

**Solution.**
1. **2 sur 79** (ligne `79 tests, 2 en echec, 0 en attente`).
2. `tests/test_arguments.cpp` ligne 14 et `tests/test_journal.cpp` ligne 19.
3. Le programme a produit `data/exemple.log` ; le test attendait `data/autre.log`.
4. Pour ctest, **tout l'exécutable** `tests_unitaires` est un seul test (`add_test`). Les 79 tests sont ceux de `mini_test.h` à l'intérieur : c'est la ligne `79 tests, 2 en echec, 0 en attente` qui compte.
5. Lire le **premier** `ECHEC`, ouvrir le fichier à la ligne indiquée, et se demander si c'est le test ou le code qui a tort. Reproduire en local avec `ctest --test-dir build -C Release --output-on-failure`.

Un autre cas fréquent : le code ne **compile** pas. Le journal s'arrête alors à l'étape *Compiler* et la première ligne contenant `error:` indique le fichier, la ligne et la raison (par exemple `no match for 'operator=='` quand on compare un `int` à un `std::string`). Les lignes `note:` qui suivent sont des pistes : lisez-les en dernier.

## 6. Échecs fréquents et remèdes

| Symptôme dans le journal | Cause probable | Remède |
|---|---|---|
| `No tests were found!!!` | `-C Release` oublié, ou `enable_testing()` absent | vérifier `ci.yml` et `CMakeLists.txt` |
| `Cannot open include file` / `No such file` | fichier non commité, ou casse différente (`Journal.h` / `journal.h`) | `git status` ; Linux distingue majuscules et minuscules |
| Test OK sous Windows, échec sous Linux (ou l'inverse) | fin de ligne, chemin, comportement du compilateur | lire la première ligne rouge ; reproduire en local |
| `ECHEC ... : ... vaut X au lieu de Y` | un test échoue | comprendre **pourquoi** avant de modifier le test |
| Le workflow ne se lance pas | fichier pas dans `.github/workflows/`, mauvaise indentation YAML, mauvaise branche | vérifier le chemin et les 2 espaces d'indentation |
| `Permission denied` à la création d'une Release | `permissions: contents: write` absent de `release.yml` | l'ajouter |
| Exécution très longue | machine saturée, minutes épuisées (dépôt privé) | dépôt public, ou relancer plus tard |

## 7. Les bonnes pratiques d'équipe

1. **Un rouge se corrige tout de suite** : c'est la priorité de l'équipe, avant toute nouvelle story.
2. Ne jamais fusionner une PR rouge. La protection de branche (guide Git, § 9) l'interdit.
3. On ne « corrige » pas un test pour le faire passer sans comprendre pourquoi il échoue.
4. La CI doit rester **courte** (quelques minutes) : sinon on cesse de l'attendre.
5. Aucun secret (mot de passe, jeton) dans le code ni dans le YAML ; GitHub propose *Settings → Secrets* pour cela.
6. Un badge dans le `README.md` rend l'état visible à tous :
   `![CI](https://github.com/<compte>/<depot>/actions/workflows/ci.yml/badge.svg)`

## 8. La livraison continue : `release.yml`

```yaml
on:
  push:
    tags: [ 'v*' ]                 # se déclenche quand on pousse une étiquette vXXX
permissions:
  contents: write                  # autorisation de créer une Release
jobs:
  publier:
    runs-on: windows-latest
    steps:
      - uses: actions/checkout@v4
      - run: cmake -S . -B build
      - run: cmake --build build --config Release
      - run: ctest --test-dir build -C Release --output-on-failure
      - run: gh release create ${{ github.ref_name }} build/Release/cyberlog.exe --generate-notes
        env:
          GH_TOKEN: ${{ github.token }}
```

Enchaînement : `git tag -a v1.0.0 -m "..."` → `git push origin v1.0.0` → GitHub compile, teste, et publie la Release avec `cyberlog.exe`. Si un test échoue, **rien n'est publié**.

## 9. Ajouter une étape : le banc d'essai (bonus, US-09)

Dans `ci.yml`, après les tests :

```yaml
      - name: Banc d'essai
        if: runner.os == 'Linux'
        run: |
          ./build/generateur 20000 build/essai.log
          ./build/banc_essai build/essai.log | tee build/banc_essai.txt
      - uses: actions/upload-artifact@v4
        if: runner.os == 'Linux'
        with:
          name: resultats
          path: build/banc_essai.txt
```

À chaque PR, le temps des deux versions de la détection est conservé : on peut **voir** une régression de performance.

## 10. Les autres étapes de `ci.yml` (version 2027)
| Étape ou job | Rôle |
|---|---|
| Serveur et rafale (Linux) | lance `serveur`, puis `rafale 4 20000` : échec si le total n'est pas 80005 |
| Job *threads-sanitizer* | compile avec `-fsanitize=thread` et lance les tests de threads |
| Job *documentation* | `doxygen Doxyfile` ; artefact `documentation-doxygen` avec la liste des avertissements |
Voir aussi `guide-doxygen.md`.
