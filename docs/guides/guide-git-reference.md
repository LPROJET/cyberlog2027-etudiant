# Guide de référence Git et GitHub : mini-projet Cyber (CyberLog 2027)

Ce guide est un **ouvrage de référence** : on y revient quand une commande ou un message d'erreur pose problème. Il complète le guide pas à pas `guide-git-github` (le cycle d'une story, séance par séance) : celui-là dit **quoi faire**, celui-ci explique **pourquoi** et donne **la solution aux problèmes fréquents**.

Les exemples sont ceux de CyberLog : dépôt `cyberlog2027-g1` ou `-g2` dans l'organisation **LPROJET**, branches `feature/us-NN-sujet`, messages `feat: … (US-xx)`.

> **Tout Git se fait en console** (terminal de Visual Studio, Git Bash ou PowerShell). Visual Studio sert à ouvrir, compiler, tester et déboguer.

## Les huit gestes à connaître par cœur

1. `git status` : où j'en suis ? (à taper **avant et après** chaque autre commande)
2. `git switch main` puis `git pull` : je pars d'un `main` à jour.
3. `git switch -c feature/us-NN-sujet` : je crée ma branche.
4. `git add <fichiers>` : je choisis ce qui entre dans le commit.
5. `git commit -m "feat: … (US-NN)"` : je ferme le carton.
6. `git push -u origin feature/us-NN-sujet` : j'envoie ma branche (`git push` ensuite).
7. Pull request sur GitHub, relue par le binôme suivant, CI verte, *Squash and merge*.
8. `git switch main` puis `git pull` : je reviens sur `main` à jour.

## Les quatre interdits

- **Aucun commit direct sur `main`** : tout passe par une branche et une pull request relue.
- **Aucun secret dans le dépôt** : mot de passe, jeton (*token*), clé `.key`, fichier `.env`. Voir « j'ai commité un mot de passe ou une clé » (groupe 6).
- **Pas de `git add .` sans avoir lu `git status`** : on y glisse un dossier `build/` ou un fichier personnel.
- **Aucune fusion avec une CI rouge**, même « pour gagner du temps ».

## Comprendre Git en 5 minutes

Git prend des photos de tout votre projet, une photo à chaque `commit`, et les range dans l'ordre. Vous pouvez ainsi revenir à n'importe quelle photo, et travailler à plusieurs sans vous écraser. Image de la vie quotidienne : un déménagement. Vous posez les objets dans un carton (`git add`), vous fermez et étiquetez le carton (`git commit`), puis le camion l'emmène à l'entrepôt commun (`git push`).

Tout le guide repose sur **quatre endroits**. Quand une commande vous surprend, demandez-vous : « entre quels endroits déplace-t-elle mes fichiers ? »

![Les quatre endroits de Git : trois commandes d'envoi, une de retour](images/git-4-endroits.png)

Lisez de gauche à droite : `git add`, `git commit`, puis `git push`. `git pull` fait le chemin inverse. `git clone` copie d'un coup tout le dépôt GitHub chez vous.

| Endroit                           | Où c'est                                        | Image du déménagement |
|--------------------------------------------------------------------------|----------------------------------------------------------------------------------------|--------------------------------------------------------------|
| Dossier de travail                                                       | Vos fichiers sur le disque, ceux que vous éditez                                       | La pièce où vous triez vos affaires                          |
| Zone de préparation (*index*, *staging*)                                 | Ce que vous avez choisi d'envoyer au prochain commit                                   | Le carton ouvert, que vous remplissez                        |
| Dépôt local                                                              | L'historique complet, dans le dossier caché `.git` | Le carton fermé et étiqueté, dans votre garage               |
| Dépôt distant (`origin`, sur GitHub) | La copie partagée par l'équipe                                                         | L'entrepôt commun                                            |

### Vocabulaire

| Mot   | Définition simple             | Exemple                                                                     |
|----------------------------------------------|----------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------|
| Dépôt (*repository*)                         | Le projet et tout son historique                                     | Le dossier `cyberlog`                                                          |
| Commit                                       | Une photo du projet, avec un message et un auteur                    | « feat: ajout du générateur de logs »                                                                              |
| Branche                                      | Une ligne de photos parallèle, pour travailler sans gêner les autres | `feature/us-03-force-brute`                                                           |
| `main`   | La branche principale : la version qui doit toujours compiler        |                                                                                                                    |
| `HEAD`   | « Vous êtes ici » : le commit sur lequel vous travaillez             |                                                                                                                    |
| `origin` | Le nom donné au dépôt GitHub de l'équipe                             | `git push origin main`                                                         |
| Clone                                        | Une copie complète du dépôt GitHub sur votre poste                   | `git clone <adresse>`                                                        |
| Merge (fusion)                               | Réunir le travail de deux branches                                   | Fusionner `feature/us-03-force-brute` dans `main` |
| Conflit                                      | Deux personnes ont modifié les mêmes lignes : Git demande de choisir | Voir le groupe 5                                                                                                   |
| Pull Request (PR)                            | Une demande de fusion sur GitHub, avec relecture par l'équipe        | Voir la partie GitHub                                                                                              |
| Tag                                          | Une étiquette sur un commit important                                | `v1.0.0` pour la remise du projet                                              |

## Groupe 1 : démarrer

À faire une seule fois par poste, puis une fois par projet. Les commandes se tapent dans *Git Bash*, PowerShell, ou le terminal de VS Code.

| Commande                                   | À quoi elle sert                                                              | Exemple                                             |
|-----------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------|
| `git --version`                               | Vérifier que Git est installé                                                                                        | `git --version`                                        |
| `git config --global user.name`               | Déclarer votre nom (il signe vos commits)                                                                            | `git config --global user.name "Prénom Nom"`           |
| `git config --global user.email`              | Déclarer votre e-mail (le même que sur GitHub)                                                                       | `git config --global user.email "prenom@exemple.fr"`   |
| `git config --global init.defaultBranch main` | Nommer `main` la première branche                                                |                                                                                            |
| `git config --global core.autocrlf true`      | Windows : gère les fins de ligne (supprime les avertissements « LF will be replaced by CRLF »)                       |                                                                                            |
| `git config --global pull.rebase true`        | Un `git pull` range proprement vos commits au lieu de créer des fusions inutiles |                                                                                            |
| `git config --list`                           | Relire votre configuration                                                                                           |                                                                                            |
| `git init`                                    | Transformer le dossier courant en dépôt Git                                                                          | `git init`                                             |
| `git clone <adresse>`                       | Copier un dépôt GitHub existant                                                                                      | `git clone https://github.com/LPROJET/cyberlog2027-g1.git` |

### Exemple complet : premier jour

``` bash
git --version
git config --global user.name "Prénom Nom"
git config --global user.email "prenom.nom@exemple.fr"
git config --global init.defaultBranch main
git config --global core.autocrlf true
git config --global pull.rebase true

cd <votre dossier de travail>
git clone https://github.com/LPROJET/cyberlog2027-g1.git
cd cyberlog2027-g1
git status
```

Résultat attendu : `On branch main` et `nothing to commit, working tree clean`.

### Solution : un dossier avec des espaces ou des parenthèses

Un dossier comme `cyberlog2027-g1 (1)` (un ZIP téléchargé deux fois, par exemple) fonctionne, mais certains scripts s'y perdent. Clonez avec `git clone`, qui crée un dossier au nom simple :

``` bash
git clone https://github.com/LPROJET/cyberlog2027-g1.git
```

Si vous devez garder un chemin avec espaces, mettez-le entre guillemets : `cd "C:\projets\cyberlog2027-g1 (1)"`.

### Solution : transformer un dossier existant en dépôt

Vous avez déjà le code sur le disque (un essai personnel, par exemple) :

``` bash
cd mon-essai
git init
git status
```

Avant le premier `git add`, créez le `.gitignore` (voir la partie CyberLog), sinon le dossier `build/` sera enregistré. Dans le projet CyberLog vous n'aurez pas à faire ceci : le dépôt de votre groupe est créé à partir du modèle de l'enseignant.

## Groupe 2 : le travail quotidien

Ce sont les commandes que vous tapez dix fois par jour. Réflexe à prendre : `git status` **avant et après** chaque autre commande, comme regarder dans le rétroviseur avant de démarrer.

| Commande                       | À quoi elle sert | Exemple                                                |
|-----------------------------------------------------------------------|---------------------------------------------------------|-----------------------------------------------------------------------------------------------|
| `git status`                      | Voir ce qui a changé et ce qui est prêt à être commité  | `git status`                                              |
| `git add <fichier>`             | Mettre un fichier dans le carton                        | `git add src/journal.cpp`                                 |
| `git add <dossier>`             | Ajouter tout un dossier                                 | `git add src/`                                            |
| `git add -p`                      | Choisir morceau par morceau ce qui part dans le commit  | `git add -p src/journal.cpp`                              |
| `git commit -m "message"`         | Fermer le carton et l'étiqueter                         | `git commit -m "feat: lire le journal ligne par ligne (US-01)"` |
| `git diff`                        | Voir les modifications pas encore préparées             | `git diff src/journal.cpp`                                |
| `git diff --staged`               | Voir ce qui partira dans le prochain commit             | `git diff --staged`                                       |
| `git log --oneline`               | Lire l'historique, un commit par ligne                  | `git log --oneline -10`                                   |
| `git log --oneline --graph --all` | Voir l'historique avec les branches dessinées           |                                                                                               |
| `git show <commit>`             | Voir le détail d'un commit                              | `git show a1b2c3d`                                        |
| `git mv ancien nouveau`           | Renommer un fichier en gardant son historique           | `git mv src/log.cpp src/journal.cpp`                      |
| `git rm <fichier>`              | Supprimer un fichier du projet                          | `git rm src/vieux.cpp`                                    |

### Exemple : une boucle de travail complète

Vous venez d'ajouter la fonction d'écriture dans `src/journal.cpp` :

``` bash
git status # journal.cpp est "modified", en rouge
git diff # relire mes changements ligne par ligne
git add src/journal.cpp # le fichier passe en vert
git status # "Changes to be committed"
git commit -m "feat: lire le journal ligne par ligne (US-01)"
git log --oneline -3 # mon commit est en haut
```

### Bien écrire un message de commit

Un bon message répond à : « que fait ce commit ? ». Forme imposée dans CyberLog : `type: phrase courte (US-xx)`, où `US-xx` est la story concernée.

| Type    | Quand l'utiliser                    | Exemple                                      |
|------------------------------------------------|----------------------------------------------------------------------------|-------------------------------------------------------------------------------------|
| `feat`     | Une nouvelle fonction                                                      | `feat: option --seuil de la détection (US-03)`   |
| `fix`      | Une correction                                                             | `fix: corrige le seuil du test (US-05)`        |
| `docs`     | De la documentation                                                        | `docs: commente la fonction analyser (US-01)` |
| `test`     | Des tests                                                                  | `test: cas du fichier vide (US-01)`            |
| `refactor` | Un réarrangement sans changement de comportement                           | `refactor: sépare la lecture et l'analyse (US-02)`      |
| `chore`    | Le reste (configuration, `.gitignore`) | `chore: ignore le dossier build`                |

Mauvais : `modif`, `ok`, `fini`, `truc`. Bon : `fix: protège le compteur avec un mutex (US-13)`.

### Solution : j'ai ajouté un fichier par erreur avant le commit

``` bash
git restore --staged src/brouillon.cpp # le fichier sort du carton, ses modifications restent
```

### Solution : je ne sais plus où j'en suis

``` bash
git status
git log --oneline --graph --all -15
```

Ces deux commandes ne modifient rien : vous pouvez les taper sans risque.

## Groupe 3 : les branches

Une branche est une copie de travail à vous, comme une feuille de brouillon posée sur le cahier commun. Vous y essayez, vous cassez, vous recommencez, sans gêner personne. Quand c'est bon, on recopie au propre dans `main`.

| Commande                     | À quoi elle sert   | Exemple                              |
|---------------------------------------------------------------------|-----------------------------------------------------------|-----------------------------------------------------------------------------|
| `git branch`                    | Lister vos branches locales (l'étoile marque la courante) | `git branch`                            |
| `git branch -a`                 | Lister aussi celles de GitHub                             | `git branch -a`                         |
| `git switch <branche>`        | Changer de branche                                        | `git switch main`                       |
| `git switch -c <branche>`     | Créer une branche **et** s'y placer                       | `git switch -c feature/us-03-force-brute`      |
| `git branch -m <nouveau_nom>` | Renommer la branche courante                              | `git branch -m feature/us-03-alertes` |
| `git branch -d <branche>`     | Supprimer une branche déjà fusionnée                      | `git branch -d feature/us-03-force-brute`      |
| `git branch -D <branche>`     | Supprimer de force (travail non fusionné perdu)           | À éviter                                                                    |
| `git branch -vv`                | Voir quelle branche GitHub suit chaque branche locale     |                                                                             |

`git checkout` fait la même chose que `git switch` et on le trouve encore partout sur Internet. Préférez `switch` : il ne fait qu'une seule chose, donc il se trompe moins.

### Nommer ses branches

Un nom lisible dit **qui fait quoi** : `type/sujet`.

| Préfixe | Usage | Exemple                 |
|------------------------------------------------|----------------------------------------------|----------------------------------------------------------------|
| `feature/` | Nouvelle fonction                            | `feature/us-13-compteur`     |
| `fix/`     | Correction                                   | `fix/us-05-seuil-test`   |
| `docs/`    | Documentation                                | `docs/us-12-fiche-exploitation`  |
| `test/`    | Ajout de tests                               | `test/us-01-cas-limites` |

### Exemple : une journée sur une branche

``` bash
git switch main
git pull # récupérer le travail des autres
git switch -c feature/us-03-force-brute # ma feuille de brouillon
# ... je code, je teste ...
git add src/forcebrute.cpp
git commit -m "feat: détecter la force brute (US-03)"
git switch main # je retourne au cahier commun
git switch feature/us-03-force-brute # et je reviens à mon brouillon
```

### Solution : « Git refuse de changer de branche »

Message : `Your local changes would be overwritten by checkout`. Vous avez des modifications non commitées qui gêneraient. Trois choix :

1.  Les commiter : `git add ...` puis `git commit -m "..."`.

2.  Les mettre de côté un moment : `git stash`, puis `git switch autre-branche` (voir groupe 7).

3.  Les abandonner (attention, définitif) : `git restore <fichier>`.

### Solution : j'ai travaillé sur `main` par erreur, sans commiter

Rien n'est perdu. Créez la bonne branche : vos modifications la suivent.

``` bash
git switch -c feature/mon-sujet
```

## Groupe 4 : partager avec l'équipe

Vos commits restent dans votre garage tant que vous ne les envoyez pas. Ces commandes font circuler le travail entre votre poste et GitHub (`origin`).

| Commande                            | À quoi elle sert                                             | Exemple                                                         |
|----------------------------------------------------------------------------|-----------------------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------|
| `git remote -v`                        | Voir l'adresse du dépôt distant                                                                     | `git remote -v`                                                    |
| `git remote add origin <adresse>`    | Relier un dépôt local à GitHub                                                                      | `git remote add origin https://github.com/LPROJET/cyberlog2027-g1.git` |
| `git fetch`                            | **Regarder** ce qui est arrivé sur GitHub, sans toucher à vos fichiers                              | `git fetch origin`                                                 |
| `git pull`                             | **Récupérer et intégrer** le travail des autres (fetch + mise à jour)                               | `git pull`                                                         |
| `git push`                             | Envoyer vos commits sur GitHub                                                                      | `git push`                                                         |
| `git push -u origin <branche>`       | Premier envoi d'une nouvelle branche (le `-u` mémorise le lien) | `git push -u origin feature/us-03-force-brute`                            |
| `git push origin --delete <branche>` | Supprimer une branche sur GitHub                                                                    | `git push origin --delete feature/us-03-force-brute`                      |
| `git branch -vv`                       | Voir si vous êtes en avance ou en retard sur GitHub                                                 |                                                                                                        |

`fetch` est la lecture seule : comme regarder la boîte aux lettres sans ouvrir les enveloppes. `pull` ouvre les enveloppes et range le contenu. En cas de doute, faites `fetch` puis `git status`.

### Le rythme sain de l'équipe

1.  Le matin : `git switch main`, `git pull`.

2.  Avant de coder : `git switch -c feature/us-NN-sujet`.

3.  Pendant : de petits commits, et `git push` en fin de séance, même si c'est inachevé (c'est une sauvegarde).

4.  En fin de séance : `git status` doit afficher « working tree clean ».

### Exemple : envoyer sa branche

``` bash
git push -u origin feature/us-03-force-brute # la première fois
# ... encore du travail ...
git add src/forcebrute.cpp
git commit -m "fix: évite la division par zéro (US-03)"
git push # ensuite, ça suffit
```

### Solution : `! [rejected] ... (fetch first)`

Quelqu'un a envoyé des commits avant vous sur la même branche. Git refuse d'écraser leur travail. Récupérez-le d'abord :

``` bash
git pull --rebase
git push
```

Si `git pull` signale un conflit, passez au groupe 5.

### Solution : `fatal: Authentication failed`

GitHub n'accepte plus le mot de passe de votre compte dans le terminal. Utilisez la connexion par navigateur (voir la partie GitHub, étape 2), ou `gh auth login`.

### Solution : `git push` demande `--set-upstream`

La branche n'est pas encore connue de GitHub. Tapez la commande que Git propose, c'est-à-dire :

``` bash
git push -u origin <nom-de-la-branche>
```

## Groupe 5 : fusionner et résoudre les conflits

Un conflit n'est pas une erreur grave. C'est Git qui dit : « vous avez tous les deux modifié ces lignes, je ne sais pas laquelle garder, choisissez ». Image : deux personnes corrigent la même phrase d'un devoir partagé.

| Commande                            | À quoi elle sert                                                                   | Exemple        |
|----------------------------------------------------------------------------|---------------------------------------------------------------------------------------------------------------------------|-------------------------------------------------------|
| `git merge <branche>`                | Faire entrer une branche dans celle où vous êtes                                                                          | `git merge origin/main`  |
| `git merge --abort`                    | Annuler une fusion qui tourne mal, retour à l'état d'avant                                                                |                                                       |
| `git rebase main`                      | Rejouer vos commits par-dessus la dernière version de `main` (historique plus propre) | `git rebase main` |
| `git rebase --continue`                | Poursuivre le rebase après avoir résolu un conflit                                                                        |                                                       |
| `git rebase --abort`                   | Annuler le rebase, retour à l'état d'avant                                                                                |                                                       |
| `git status`                           | Lister les fichiers en conflit (« both modified »)                                                                        |                                                       |
| `git diff --name-only --diff-filter=U` | Ne lister que les fichiers encore en conflit                                                                              |                                                       |

**Recommandation pour l'équipe** : pour mettre votre branche à jour avec `main`, faites `git fetch origin` puis `git merge origin/main` (c'est la méthode du projet) ; le `rebase` est plus avancé, ne l'utilisez que si l'enseignante vous le demande. Ne faites **jamais** de rebase sur une branche que quelqu'un d'autre utilise aussi.

### Exemple complet de conflit, pas à pas

Deux binômes ajoutent chacun une déclaration au même endroit du fichier `src/detection.h`. (`CMakeLists.txt` conflit rarement : il compile automatiquement tous les `tests/test_*.cpp` et `outils/*.cpp`.)

**1. Vous mettez votre branche à jour :**

``` bash
git switch feature/us-03-force-brute
git fetch origin
git merge origin/main
```

**2. Git répond :**

``` bash
Auto-merging src/detection.h
CONFLICT (content): Merge conflict in src/detection.h
Automatic merge failed; fix conflicts and then commit the result.
```

**3. Vous ouvrez `src/detection.h`.** Git y a écrit les deux versions entre des marques :

``` bash
<<<<<<< HEAD
int compterEchecs(const std::vector<Ligne>& lignes);
=======
bool estSuspect(const Ligne& ligne);
>>>>>>> main
```

- Entre `<<<<<<< HEAD` et `=======` : **votre** version.

- Entre `=======` et `>>>>>>> main` : la version de **l'autre**.

**4. Vous décidez.** Ici, les deux déclarations sont utiles : gardez les deux et **supprimez les trois lignes de marques**.

``` bash
int compterEchecs(const std::vector<Ligne>& lignes);
bool estSuspect(const Ligne& ligne);
```

**5. Vous vérifiez que ça marche, puis vous terminez :**

``` bash
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
git add src/detection.h
git commit -m "merge: intègre main dans feature/us-03-force-brute"
git push
```

VS Code facilite le travail : au-dessus de chaque conflit, il propose *Accept Current*, *Accept Incoming* ou *Accept Both*.

### Prévenir les conflits

- Faites `git pull` avant de commencer et plusieurs fois par jour.

- Faites de petites branches qui vivent peu de jours.

- Prévenez l'équipe avant de toucher un fichier partagé (`CMakeLists.txt`, un en-tête commun) : un message suffit.

- Un fichier = un propriétaire quand c'est possible : une classe par fichier, un étudiant par classe.

### Solution : je suis perdu en plein conflit

``` bash
git merge --abort # ou git rebase --abort
```

Vous retrouvez exactement l'état d'avant. Respirez, puis recommencez calmement ou demandez de l'aide.

## Groupe 6 : annuler et corriger

Git garde tout : presque chaque erreur se répare. Choisissez la commande selon **où en est la modification** (pas commitée, commitée, ou déjà envoyée sur GitHub). Le niveau de danger est indiqué.

| Situation                                        | Commande                                                                                   | Danger |
|-----------------------------------------------------------------------------------------|-----------------------------------------------------------------------------------------------------------------------------------|-----------------------------------------------|
| Annuler mes modifications d'un fichier, pas encore préparé                              | `git restore <fichier>`                                                                     | Les modifications sont **perdues**            |
| Retirer un fichier du carton (`git add` par erreur) | `git restore --staged <fichier>`                                                            | Aucun                                         |
| Corriger le message du dernier commit, pas encore envoyé                                | `git commit --amend -m "nouveau message"`                                                     | Faible                                        |
| Ajouter un oubli au dernier commit, pas encore envoyé                                   | `git add <fichier>` puis `git commit --amend --no-edit` | Faible                                        |
| Défaire le dernier commit mais garder le travail                                        | `git reset --soft HEAD~1`                                                                     | Faible                                        |
| Défaire le dernier commit et sortir les fichiers du carton                              | `git reset HEAD~1`                                                                            | Faible                                        |
| Annuler un commit **déjà envoyé**                                                       | `git revert <commit>`                                                                       | Aucun : crée un commit inverse                |
| Tout effacer et revenir à un commit                                                     | `git reset --hard <commit>`                                                                 | **Élevé** : travail non commité perdu         |
| Retrouver un commit « perdu »                                                           | `git reflog`                                                                                  | Aucun : c'est le journal de secours           |
| Voir ce qu'un nettoyage supprimerait                                                    | `git clean -n`                                                                                | Aucun (simple aperçu)                         |

### Règle d'or

Tant qu'un commit n'est **pas envoyé** (`push`), vous pouvez le modifier librement. Une fois envoyé et vu par les autres, on ne réécrit plus l'historique : on ajoute un commit qui corrige (`git revert`).

### Exemple : annuler un commit envoyé par erreur

Le commit `a1b2c3d` a cassé la compilation et il est déjà sur GitHub :

``` bash
git log --oneline -5 # repérer l'identifiant a1b2c3d
git revert a1b2c3d # Git crée un commit qui défait celui-là
git push
```

### Solution : j'ai commité sur `main` au lieu de ma branche

Le commit n'est pas encore envoyé :

``` bash
git branch feature/mon-sujet # une étiquette sur mon commit
git reset --hard origin/main # main retrouve l'état de GitHub
git switch feature/mon-sujet # mon commit est sur la bonne branche
```

Avant de taper `reset --hard`, lisez `git status` : il doit être propre, sinon le travail non commité serait perdu.

### Solution : j'ai commité un mot de passe ou une clé

Supprimer le fichier dans un nouveau commit ne suffit pas : le secret reste dans l'historique et sur GitHub.

1.  **Changez le mot de passe ou la clé immédiatement** : c'est la seule vraie protection.

2.  Prévenez l'enseignante.

3.  Retirez le fichier du suivi et ignorez-le :

``` bash
git rm --cached config/secret.txt
echo "config/secret.txt" >> .gitignore
git add .gitignore
git commit -m "chore: ignore le fichier de secrets"
git push
```

Purger l'historique est possible mais délicat : demandez de l'aide avant.

### Solution : j'ai perdu un commit après un `reset`

``` bash
git reflog # liste tout ce où HEAD est passé
git switch -c secours a1b2c3d # recrée une branche sur le commit retrouvé
```

Le `reflog` garde les commits pendant plusieurs semaines : la plupart du temps, rien n'est perdu.

## Groupe 7 : les outils utiles

Ces commandes ne sont pas « du quotidien », mais elles sauvent des situations.

| Commande                  | À quoi elle sert                   | Exemple                                |
|------------------------------------------------------------------|---------------------------------------------------------------------------|-------------------------------------------------------------------------------|
| `git stash`                  | Mettre de côté mon travail en cours, comme poser un tiroir sur une chaise | `git stash push -m "essai threads"`       |
| `git stash list`             | Voir les tiroirs mis de côté                                              |                                                                               |
| `git stash pop`              | Remettre le dernier tiroir en place                                       |                                                                               |
| `git tag -a v1.0.0 -m "..."` | Étiqueter un commit important (livraison, fin de sprint)                  | `git tag -a v1.0.0 -m "Remise du projet"` |
| `git push origin v1.0.0`     | Envoyer l'étiquette sur GitHub                                            |                                                                               |
| `git blame <fichier>`      | Voir qui a écrit chaque ligne et quand                                    | `git blame src/journal.cpp`               |
| `git log -p <fichier>`     | Voir toutes les modifications d'un fichier                                | `git log -p src/journal.cpp`              |
| `git log --author="Nom"`     | Filtrer l'historique par personne                                         |                                                                               |
| `git grep "mutex"`           | Chercher un mot dans tous les fichiers suivis                             | `git grep "std::mutex"`                   |
| `git cherry-pick <commit>` | Copier un seul commit d'une branche à une autre                           | `git cherry-pick a1b2c3d`                 |
| `git bisect`                 | Retrouver quel commit a introduit un bug, par dichotomie                  | voir ci-dessous                                                               |
| `git shortlog -sn`           | Compter les commits par personne                                          |                                                                               |

### Exemple : `git stash`, « je dois changer de branche vite »

Vous êtes en plein travail sur `feature/us-03-force-brute`, un collègue vous demande de regarder `main` :

``` bash
git stash push -m "force brute a moitié fini"
git switch main
# ... je regarde, je teste ...
git switch feature/us-03-force-brute
git stash pop # je retrouve mon travail tel quel
```

### Exemple : `git bisect`, « ça marchait la semaine dernière »

Vous cherchez le commit qui a cassé les tests. Git vous fait tester par dichotomie, comme deviner un nombre entre 1 et 100 en 7 essais :

``` bash
git bisect start
git bisect bad # la version actuelle est cassée
git bisect good a1b2c3d # ce commit-là fonctionnait
# Git se place sur un commit du milieu : compilez et testez, puis
git bisect good # ou : git bisect bad
# ... Git annonce le premier mauvais commit
git bisect reset # retour à la normale
```

### Le fichier `.gitignore`

Il liste ce que Git doit **ne jamais enregistrer** : fichiers générés par la compilation, réglages personnels, secrets. Il se met à la racine du projet et se commite comme le reste.

``` bash
# Un commentaire se met sur sa propre ligne
# Un dossier entier
build/
# Tous les fichiers .obj
*.obj
# Tous les journaux
*.log
# Sauf celui-ci
!important.log
```

Un commentaire doit être seul sur sa ligne (il commence par `#`) : écrit après un motif, il serait lu comme une partie du nom.

Piège classique : `.gitignore` n'agit que sur les fichiers **pas encore suivis**. Si `build/` est déjà enregistré :

``` bash
git rm -r --cached build
git commit -m "chore: retire build/ du suivi"
```

Le dossier reste sur votre disque, il sort seulement de Git.

## CyberLog : règles d'équipe et situations réelles

Cette partie applique les groupes précédents à votre projet C++ (CMake, `cyberlog_lib`, `tests_unitaires`, `serveur`, `outils/`). Les noms de fichiers sont des exemples proches du dépôt : adaptez-les à votre story.

### Le `.gitignore` du projet

Il est **déjà dans le dépôt modèle** : vous n'avez rien à créer. Il exclut les dossiers de compilation, les fichiers de Visual Studio (`.vs/`, `*.sln`, `*.vcxproj`, `*.user`…) et les binaires (`*.exe`, `*.obj`, `*.o`, `*.pdb`…) : **aucun** de ces fichiers ne doit entrer dans le dépôt. Le voici, pour comprendre pourquoi :

``` bash
# Dossiers de génération (CMake, Visual Studio, CI)
build/
out/
cmake-build-*/
CMakeFiles/
CMakeCache.txt
Testing/
CMakeUserPresets.json
CMakeSettings.json

# Visual Studio et autres éditeurs : jamais dans le dépôt
.vs/
.vscode/
.idea/
*.sln
*.vcxproj
*.vcxproj.*
*.user
*.suo
*.ipch
*.VC.db
*.VC.opendb
x64/
x86/
Debug/
Release/

# Binaires et fichiers produits par la compilation
*.exe
*.dll
*.obj
*.o
*.a
*.lib
*.so
*.dylib
*.pdb
*.ilk
*.idb
*.pch
*.exp
*.out
*.gch

# Fichiers produits par les essais
rapport*.txt
data/generated/
docs/doxygen/

# Ne JAMAIS déposer de mot de passe ou de jeton
*.key
.env

# Remarque : *.log n'est PAS ignoré, car data/exemple.log et les autres journaux de test sont suivis.
```

**Contrôle à faire avant une pull request** : cette commande ne doit **rien afficher**.

``` bash
git ls-files | grep -Ei "(^|/)(\.vs|x64|Debug|Release|build)/|\.(exe|dll|obj|o|a|lib|pdb|sln|vcxproj|user)$"
```

Si elle affiche des fichiers : `git rm -r --cached <chemin>`, puis commit (voir le piège ci-dessus).

Deux points d'attention :

- `data/exemple.log` est **suivi par Git** (les tests et les exercices en ont besoin). Ne mettez donc **pas** `*.log` dans le `.gitignore` : cela ne retire pas un fichier déjà suivi, mais cela cacherait vos futurs fichiers `.log` utiles. Les données volumineuses produites par le générateur vont dans `data/generated/`, qui est ignoré.
- Un fichier **déjà** commité reste suivi même s'il est ensuite ajouté au `.gitignore` : il faut `git rm --cached <fichier>`.

### Les règles de l'équipe

| Règle | Pourquoi |
|---|---|
| `main` doit toujours compiler et passer `ctest` | Tout le monde repart de `main` à chaque séance |
| On ne commite **jamais** directement sur `main` | La relecture attrape les erreurs avant qu'elles gênent l'équipe |
| Une branche = une story, nommée `feature/us-NN-sujet` (minuscules) | On sait qui fait quoi en lisant `git branch -a` |
| Une PR est relue par **le binôme suivant** (relecture en anneau) | Deux paires d'yeux, et on apprend du code des autres |
| Fusion par **Squash and merge**, puis *Delete branch* | Un commit propre par story sur `main` |
| On compile **et** on lance `ctest` avant de pousser | La CI ne doit pas être le premier test |
| Un fichier partagé (`src/detection.h`, `CMakeLists.txt`) modifié : on prévient au point de séance | Évite les conflits à la source |

### Avant chaque `git push` : la routine de 4 commandes

``` bash
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
git status
git diff --staged
```

La CI compile en **Release**. Quand CMake produit un projet **multi-configuration** (c'est le cas en console sous Windows, où il choisit par défaut le générateur Visual Studio), l'option `-C <configuration>` est **obligatoire** pour `ctest` : sans elle, vous obtenez `Test not available without configuration`. Si vous compilez en Debug en local, utilisez `-C Debug` au même endroit.

### Situations réelles et solutions

| Situation | Cause | Solution |
|---|---|---|
| `git status` liste des centaines de fichiers `build/...` | Le `.gitignore` du modèle a été supprimé ou le dossier a été commité avant | Restaurer le `.gitignore` ; `git rm -r --cached build` si déjà ajouté |
| Conflit dans `src/detection.h` ou `docs/04-backlog.md` | Deux binômes ont modifié les mêmes lignes | `git fetch origin`, `git merge origin/main`, garder les deux versions utiles, supprimer les marques `<<<<<<<` (groupe 5) |
| `ctest` : `Test not available without configuration` | Projet multi-configuration (console Windows) | `ctest --test-dir build -C Release --output-on-failure` |
| « Chez moi ça compile, pas chez mon collègue » | Un fichier non suivi par Git, ou un chemin écrit en dur | `git status` pour voir les fichiers oubliés ; chemins relatifs |
| Avertissement `LF will be replaced by CRLF` | Fins de ligne Windows et Linux | `git config --global core.autocrlf true` : sans danger |
| `error: failed to push some refs` | Un camarade a poussé avant vous | `git pull --rebase`, puis `git push` (ou `git fetch` + `git merge origin/<branche>`) |
| La CI est rouge sur Windows et verte sur Linux (ou l'inverse) | Chemin, majuscules, fin de ligne, ou test dépendant de l'ordre | Ouvrir le journal de l'étape en rouge (guide de l'intégration continue), corriger, repousser |
| Le test d'un camarade échoue après ma fusion | Mon changement casse son code | `git log --oneline` pour trouver le commit ; `git bisect` si besoin ; en urgence `git revert` |
| Un gros fichier généré a été commité | Il n'était pas dans un dossier ignoré | `git rm --cached <fichier>`, le placer dans `data/generated/`, commit, push |
| Mes branches `fourni/…`, `bonus/…`, `depart-seance-…` sont absentes | Le dépôt du groupe a été créé **sans** *Include all branches* | Prévenir l'enseignante : le dépôt est à recréer à partir du modèle |

### Une séance type, commande par commande

| Moment | Action | Commandes |
|---|---|---|
| Début de séance (point de 10 min) | Je pars de la dernière version | `git switch main`, `git pull`, `git switch -c feature/us-NN-sujet` |
| Pendant la séance | Je travaille par petites étapes | `git add <fichiers>`, `git commit -m "feat: … (US-NN)"`, `git push` régulièrement |
| Avant la fin | Je vérifie avant de proposer | routine de 4 commandes, `git fetch origin`, `git merge origin/main`, `git push` |
| Avant la fin | Je demande la relecture | Pull request sur GitHub (voir ci-dessous) |
| Séance suivante | Je fusionne ce qui est approuvé et je nettoie | `git switch main`, `git pull`, `git branch -d feature/us-NN-sujet` |

## GitHub pas à pas dans CyberLog

### Étape 1 : compte et outils (chacun)

Un compte GitHub (adresse e-mail personnelle ou scolaire), **Git pour Windows** (`git --version`), Visual Studio 2022 avec « Développement Desktop en C++ » (CMake inclus). La CLI `gh` est facultative : tout se fait aussi dans le navigateur.

### Étape 2 : se connecter

La première opération réseau (`git clone`, `git push`) ouvre la fenêtre de connexion du *Git Credential Manager*. GitHub n'accepte plus le mot de passe du compte en ligne de commande : n'inventez pas de jeton, utilisez cette fenêtre (ou `gh auth login`).

### Étape 3 : le dépôt du groupe (un seul membre)

Le dépôt **n'est pas créé de zéro** : il vient du modèle de l'enseignante.

1. Sur la page du dépôt modèle `cyberlog2027-etudiant` : **Use this template → Create a new repository**.
2. Propriétaire : l'organisation **LPROJET**. Nom : `cyberlog2027-g1` ou `cyberlog2027-g2`.
3. Cochez **Include all branches** (sinon les branches `fourni/`, `bonus/`, `depart-seance-…` n'existent pas).
4. *Settings → Collaborators* : ajoutez les membres du groupe **et l'enseignante**.

Les autres membres **clonent** (`git clone https://github.com/LPROJET/cyberlog2027-g1.git`). Ils ne recréent rien.

### Étape 4 : les issues et le Kanban

Chaque story est une **issue** (`US-03 …`). On l'assigne à soi et on la déplace dans *En cours* dans le tableau Kanban. La pull request écrit `Closes #<numéro>` : à la fusion, l'issue se ferme et passe dans *Terminé*.

### Étape 5 : la pull request

``` bash
git push -u origin feature/us-03-force-brute
```

Sur GitHub, le bandeau *Compare & pull request* apparaît. Le **modèle de PR** du projet s'affiche : remplissez « Story liée » (`Closes #3`), « Ce que j'ai fait », « Comment le vérifier » et cochez la *Definition of Done* honnêtement. Avec la CLI : `gh pr create --base main --title "feat: détecter la force brute (US-03)" --body "Closes #3"`.

### Étape 6 : relire la PR du binôme précédent

Dans l'onglet *Files changed*, commentez les lignes, puis *Review changes* : **Comment**, **Approve** ou **Request changes**. Regardez : la story est-elle réellement faite ? Les tests prouvent-ils quelque chose ? Le code est-il commenté en Doxygen ? Un message utile dit **quoi**, **où** et **pourquoi**.

### Étape 7 : corriger et fusionner

Pour corriger, on **commite sur la même branche** puis `git push` : la PR se met à jour. Quand la relecture est approuvée **et** que les deux coches de la CI sont vertes : **Squash and merge**, puis **Delete branch**. Ensuite `git switch main`, `git pull`, `git branch -d feature/us-03-force-brute`.

### Étape 8 : la CI est fournie

Vous n'écrivez pas de fichier `ci.yml` : il est dans le dépôt (`.github/workflows/ci.yml`, story US-10). À chaque push sur `main` et à chaque PR, GitHub compile en Release et lance `ctest` sur **Ubuntu et Windows** (deux coches). Un échec se lit dans l'onglet *Actions* : ouvrez l'étape en rouge (guide de l'intégration continue).

### Étape 9 : protéger `main` (l'enseignante ou l'administrateur du dépôt)

*Settings → Branches* (ou *Rulesets*) : exiger une pull request avec **1 approbation**, exiger que les vérifications `construire-et-tester (ubuntu-latest)` et `construire-et-tester (windows-latest)` passent. Les noms n'apparaissent dans la liste qu'après une première exécution de la CI. Sur certains comptes gratuits, cette protection n'existe que pour les dépôts publics.

### Étape 10 : livrer une version

À la fin du projet : `git switch main`, `git pull`, `git tag -a v0.1.0 -m "Première version"`, `git push origin v0.1.0`. Le workflow `release.yml` crée la *Release* GitHub.

## Dépannage et aide-mémoire

### Messages d'erreur fréquents

| Message                                                      | Signification                                                        | Solution                                                                                                                               |
|-----------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `fatal: not a git repository`                                   | Vous n'êtes pas dans le dossier du projet                                                                   | `cd` vers le dossier, ou `git init` s'il est nouveau                                                  |
| `nothing to commit, working tree clean`                         | Rien n'a changé                                                                                             | Normal : pas d'erreur                                                                                                                                                         |
| `Please tell me who you are`                                    | `user.name` et `user.email` absents | Groupe 1, commandes `git config --global`                                                                                                 |
| `error: failed to push some refs`                               | GitHub a des commits que vous n'avez pas                                                                    | `git pull --rebase`, puis `git push`                                                                  |
| `fatal: Authentication failed`                                  | Mot de passe refusé                                                                                         | Fenêtre de connexion du *Git Credential Manager* ou `gh auth login` (étape 2 de GitHub)                                                                                                       |
| `Permission denied` / `403` | Vous n'êtes pas collaborateur du dépôt                                                                      | Demander l'invitation et l'accepter                                                                                                                                           |
| `CONFLICT (content)`                                            | Deux modifications sur les mêmes lignes                                                                     | Groupe 5                                                                                                                                                                      |
| `You have unmerged paths`                                       | Un conflit n'est pas fini                                                                                   | Résoudre, `git add`, puis `git commit` ou `git rebase --continue` |
| `Your local changes would be overwritten`                       | Modifications non commitées en travers                                                                      | Commiter, ou `git stash`                                                                                                                  |
| `detached HEAD`                                                 | Vous êtes sur un vieux commit, pas sur une branche                                                          | `git switch -c ma-branche` pour garder le travail, sinon `git switch main`                            |
| `refusing to merge unrelated histories`                         | Deux historiques sans ancêtre commun                                                                        | `git pull origin main --allow-unrelated-histories` (une fois, à la mise en place)                                                         |
| `Test not available without configuration`                      | `ctest` sans configuration (Visual Studio)                              | `ctest --test-dir build -C Release --output-on-failure`                                                                                     |

### Pour demander de l'aide efficacement

Avant d'appeler l'enseignante, notez : le résultat de `git status`, la commande exacte tapée, le message d'erreur copié en entier, et ce que vous avez déjà essayé. La réponse est souvent dans les trois dernières lignes du message.

### Aide-mémoire : une commande par besoin

| Je veux... | Commande                                                                                     |
|---------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------|
| Voir où j'en suis                                 | `git status`                                                                                    |
| Voir mes modifications                            | `git diff`                                                                                      |
| Préparer un fichier                               | `git add <fichier>`                                                                           |
| Valider                                           | `git commit -m "feat: message (US-NN)"`                                                           |
| Voir l'historique                                 | `git log --oneline --graph --all`                                                               |
| Créer une branche                                 | `git switch -c feature/us-NN-sujet`                                                               |
| Changer de branche                                | `git switch <branche>`                                                                        |
| Récupérer le travail des autres                   | `git pull`                                                                                      |
| Envoyer mon travail                               | `git push` (la 1re fois : `git push -u origin <branche>`) |
| Mettre à jour ma branche avec main                | `git fetch origin` puis `git merge origin/main`|
| Abandonner une fusion ratée                       | `git merge --abort`                                                                             |
| Annuler mes modifications d'un fichier            | `git restore <fichier>`                                                                       |
| Annuler un commit déjà envoyé                     | `git revert <commit>`                                                                         |
| Mettre mon travail de côté                        | `git stash`, puis `git stash pop`                           |
| Ouvrir une Pull Request                           | `gh pr create`                                                                                  |
| Fusionner une Pull Request approuvée              | `gh pr merge --squash --delete-branch`                                                          |
| Étiqueter une version                             | `git tag -a v0.1.0 -m "..."` puis `git push origin v0.1.0`  |

### Liste de contrôle de fin de séance

- ☐ `cmake --build build --config Release` réussit.

- ☐ `ctest --test-dir build -C Release --output-on-failure` réussit.

- ☐ `git status` ne montre aucun fichier inattendu (`build/`, `.exe`, mot de passe).

- ☐ Mes commits ont un message clair.

- ☐ J'ai fait `git push` : mon travail est sauvegardé sur GitHub.

- ☐ Aucune Pull Request relue par moi n'attend depuis plus d'un jour.
