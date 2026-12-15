# Guide détaillé : Git et GitHub pas à pas

Ce guide accompagne tout le projet. Vous y reviendrez à chaque séance : ne cherchez pas à tout retenir, cherchez à **savoir où retrouver** chaque geste.

En cas de problème (conflit, commit sur la mauvaise branche, message d'erreur, annulation) : le **guide de référence** `guide-git-reference.md` donne la solution, avec les « huit gestes » et les « quatre interdits ».

## 1. Les idées en 5 minutes

| Mot | Ce que c'est | Image |
|---|---|---|
| **Dépôt** (*repository*) | Le dossier du projet **et** son historique complet | un classeur avec toutes les versions |
| **Commit** | Une sauvegarde nommée de l'état du projet, avec un message | une photo datée |
| **Branche** | Une ligne de travail parallèle, pour une story | une copie de travail jetable |
| **Dépôt distant** (`origin`) | La copie du dépôt sur GitHub | le classeur partagé |
| **Push / Pull** | Envoyer ses commits vers GitHub / récupérer ceux des autres | envoyer / recevoir |
| **Pull request** (PR) | Demande de fusion d'une branche dans `main`, avec relecture | « peux-tu relire avant que j'intègre ? » |

Les trois zones de Git :

```
 Dossier de travail  --git add-->  Zone de préparation  --git commit-->  Dépôt local  --git push-->  GitHub
 (vos fichiers)                    (ce qui ira dans le                   (historique sur             (origin)
                                    prochain commit)                      votre poste)
```

**Règle d'or de l'équipe : on ne travaille jamais directement sur `main`.** `main` contient toujours une version qui compile et dont les tests passent. Tout changement arrive par une branche, une pull request, une relecture et une CI verte.

## 2. Préparation (une seule fois par poste)

1. Installer **Git pour Windows** (Visual Studio en contient une version ; vérifiez avec `git --version` dans un terminal).
2. Se présenter à Git (le même e-mail que celui de votre compte GitHub) :
   ```
   git config --global user.name "Prénom Nom"
   git config --global user.email "prenom.nom@exemple.fr"
   ```
3. Se connecter à GitHub : la première opération réseau ouvre la même fenêtre grâce au *Git Credential Manager*.
4. **Ne jamais** écrire un mot de passe ou un jeton (*token*) dans un fichier du dépôt, ni le partager.

## 3. Récupérer le dépôt de départ

L'enseignant fournit un **dépôt modèle** (*template repository*) : `cyberlog2027-etudiant`.

1. Un seul membre du groupe, sur la page du dépôt modèle : **Use this template → Create a new repository**. Propriétaire : l'organisation **LPROJET**. Nom : `cyberlog2027-g1` ou `cyberlog2027-g2` (selon votre groupe). Cochez **Include all branches** (sinon les branches `fourni/`, `bonus/` et `depart-seance-...` ne sont pas copiées). Le contenu est copié **sans** l'historique du modèle.
2. *Settings → Collaborators* : ajouter les membres du groupe **et l'enseignant**.
3. **Chacun** clone sur son poste, **en console** (terminal de Visual Studio : *Affichage → Terminal*, ou Git Bash) :
   ```
   git clone https://github.com/LPROJET/cyberlog2027-g1.git
   cd cyberlog2027-g1
   ```
4. Ouvrir dans Visual Studio : *Fichier → Ouvrir → Dossier…* et choisir le dossier cloné. Visual Studio ne sert qu'à **ouvrir, compiler et déboguer** ; **tout Git se fait en console**.

## 4. Le cycle de travail pour une user story

Voici **le** cycle à répéter pour chaque story. Toutes les étapes se font **en console**.

| N° | Étape | Terminal |
|---|---|---|
| 1 | Prendre l'issue : l'assigner à soi, la glisser dans *En cours* (Kanban) | (GitHub) |
| 2 | Partir d'un `main` à jour | `git switch main` puis `git pull` |
| 3 | Créer la branche de la story | `git switch -c feature/us-03-force-brute` |
| 4 | Travailler : coder, compiler, lancer les tests | |
| 5 | Regarder ce qui a changé | `git status` et `git diff` |
| 6 | Choisir les fichiers du commit | `git add src/detection.cpp` |
| 7 | Commiter avec un bon message | `git commit -m "feat: détecter la force brute (US-03)"` |
| 8 | Publier la branche | `git push -u origin feature/us-03-force-brute` (la 1re fois), ensuite `git push` |
| 9 | Ouvrir la **pull request** | GitHub propose *Compare & pull request* |
| 10 | Revue + CI verte, puis fusion | *Squash and merge*, puis *Delete branch* |
| 11 | Revenir sur `main` à jour | `git switch main` puis `git pull` |

Remarques :

- Évitez `git add .` les yeux fermés : on y glisse facilement un fichier de génération ou un fichier personnel. Utilisez `git status` pour vérifier.
- Faites **plusieurs petits commits** plutôt qu'un gros : un commit = une idée.
- Dans la description de la PR, écrivez `Closes #3` (numéro de l'issue) : à la fusion, l'issue se ferme toute seule et passe dans *Terminé*.

## 5. Les messages de commit

Format : `type: ce qui change (US-xx)`, à l'impératif, en moins de 70 caractères.

| Type | Usage | Exemple |
|---|---|---|
| `feat` | nouvelle fonctionnalité | `feat: lire le journal et rejeter les lignes invalides (US-01)` |
| `fix` | correction | `fix: ignorer le retour chariot des fichiers Windows` |
| `test` | ajout ou correction de tests | `test: cas limite de la fenêtre de 60 s` |
| `docs` | documentation, diagrammes | `docs: diagramme de classes` |
| `refactor` | réorganiser sans changer le comportement | `refactor: extraire la fonction estEchec` |
| `chore` | tâches diverses (CMake, CI) | `chore: ajouter le banc d'essai à la CI` |

Mauvais messages : `modif`, `ça marche`, `final2`, `aaa`. Dans six mois, personne (vous compris) ne saura ce qu'ils signifient.

## 6. Issues, étiquettes et tableau Kanban

1. **Une issue par user story** : utilisez le modèle *User story* (*Issues → New issue*). Le titre commence par `US-xx`.
2. **Étiquettes** (*labels*) : `story`, `bug`, `must`, `should`, `could`, `sprint-1`, `sprint-2`.
3. **Jalons** (*milestones*) : un par sprint (`Sprint 1`…), avec une date de fin. On y rattache les issues du sprint : GitHub affiche le pourcentage d'avancement.
4. **Projet** : *Projects → New project → Board*. Colonnes : *Backlog*, *Sprint*, *En cours*, *En revue*, *Terminé*. Ajoutez toutes les issues (*Add item*).
5. Le **Scrum Master du jour** met le tableau à jour au point de séance : une carte qui ne bouge pas depuis deux séances est un signal d'alerte.

## 7. Pull request et revue de code

### L'auteur

- Une PR = une story, **petite** (quelques dizaines de lignes si possible).
- Relit son propre travail dans l'onglet *Files changed* **avant** de demander la revue.
- Remplit le modèle : story liée, ce qui a été fait, comment vérifier.
- Désigne un relecteur (*Reviewers*) et fait passer l'issue en *En revue*.

### Le relecteur : 6 questions

1. La PR fait-elle ce que demande la story (critères d'acceptation) ?
2. Les tests couvrent-ils les cas limites ? Un test a-t-il été ajouté pour chaque comportement nouveau ?
3. Le code est-il lisible (noms clairs, fonctions courtes) ?
4. Y a-t-il des fichiers qui n'ont rien à faire là (`build/`, `.vs/`, rapports) ?
5. La CI est-elle verte ?
6. Le message et la description sont-ils compréhensibles ?

### Comment commenter

- Un commentaire = une idée, **sur la ligne concernée** (bouton **+** bleu dans *Files changed*).
- Préciser son poids : `Question :`, `Suggestion :` ou `Bloquant :`.
- Critiquer le code, jamais la personne. Proposer une solution quand on le peut.
- Conclure par *Review changes* : **Comment**, **Approve** ou **Request changes**.

### Fusionner

Quand la PR est approuvée et la CI verte : **Squash and merge** (tous les commits de la branche en un seul sur `main`, historique lisible), puis *Delete branch*.

## 8. Les conflits : comprendre et résoudre

Un **conflit** apparaît quand deux personnes ont modifié **les mêmes lignes** du même fichier. Git ne peut pas deviner : il demande à un humain de choisir.

### Exercice guidé (à faire à deux, 20 minutes)

1. Sur `main`, la personne A et la personne B partent du même état (`git pull`).
2. A crée la branche `feature/conflit-a`, change le **commentaire de la première ligne** de `src/chrono_simple.h`, commit, push, PR, **fusion**.
3. B crée `feature/conflit-b`, change **la même ligne** autrement, commit, push, ouvre la PR : GitHub affiche *This branch has conflicts that must be resolved*.
4. B résout en local :
   ```
   git switch feature/conflit-b
   git fetch origin
   git merge origin/main
   ```
   Git annonce `CONFLICT (content)`. Le fichier contient :
   ```
   <<<<<<< HEAD
   // version de B
   =======
   // version de A (main)
   >>>>>>> origin/main
   ```
5. B **choisit** (garder une version, l'autre, ou les mélanger), **supprime les trois lignes de marqueurs** (`<<<<<<<`, `=======`, `>>>>>>>`), vérifie que le projet compile et que les tests passent.
6. `git add src/chrono_simple.h`, puis `git commit` (le message de fusion proposé convient), puis `git push`. La PR est de nouveau fusionnable.

Dans Visual Studio, ouvrir le fichier en conflit : les marqueurs sont visibles dans l'éditeur ; on peut les supprimer à la main, comme ci-dessus. La commande `git status` liste les fichiers encore en conflit.

**Pour limiter les conflits** : petites branches qui vivent peu de temps, `git pull` sur `main` chaque matin, ne pas se partager le même fichier au même moment sans se prévenir au point de séance.

## 9. Protéger la branche `main`

Dans *Settings → Branches* (ou *Rulesets*, selon l'interface) : ajouter une règle pour `main` :

- **Require a pull request before merging** (1 approbation minimum) ;
- **Require status checks to pass before merging**, en choisissant les vérifications de la CI : `construire-et-tester (ubuntu-latest)` et `construire-et-tester (windows-latest)` (elles n'apparaissent dans la liste qu'**après** une première exécution de la CI) ;
- **Do not allow bypassing the above settings** si l'option existe.

Résultat : impossible de fusionner une PR dont les tests échouent. (Sur certains comptes gratuits, cette protection n'existe que pour les dépôts **publics**.)

## 10. Étiquettes de version et Releases

Une **étiquette** (*tag*) marque un état précis du projet. On numérote en trois nombres : `v1.0.0`.

```
git switch main
git pull
git tag -a v1.0.0 -m "CyberLog 1.0.0"
git push origin v1.0.0
```

Sur GitHub : *Releases → Draft a new release* → choisir l'étiquette → *Generate release notes* → publier. Avec le fichier `release.yml` du dépôt, GitHub compile et joint `cyberlog.exe` automatiquement (voir le guide d'intégration continue).

## 11. « J'ai fait une bêtise » : remèdes

| Situation | Remède |
|---|---|
| Modifications d'un fichier à annuler (non commitées) | `git restore fichier` |
| Message du dernier commit mal écrit (pas encore poussé) | `git commit --amend -m "nouveau message"` |
| J'ai commité sur `main` au lieu d'une branche (pas encore poussé) | `git branch feature/ma-story` puis `git reset --hard origin/main` puis `git switch feature/ma-story` |
| Un commit déjà fusionné est mauvais | `git revert <identifiant>` : crée un commit qui annule l'autre (on ne réécrit jamais l'histoire partagée) |
| Je dois changer de branche mais j'ai du travail en cours | `git stash` (mettre de côté), puis `git stash pop` (reprendre) |
| Je ne retrouve plus un commit | `git reflog` liste tout ce qui s'est passé localement |
| J'ai commité `build/` ou `out/` | ajouter la ligne au `.gitignore`, puis `git rm -r --cached build/` et commit |
| J'ai commité un mot de passe ou un jeton | **le changer immédiatement** (le supprimer du dépôt ne suffit pas, l'historique le garde) et prévenir l'enseignant |

`git reset --hard` **détruit** les modifications non commitées : à n'utiliser qu'en connaissance de cause.

## 12. Travaux pratiques guidés

| TP | Objectif | Durée | Résultat attendu |
|---|---|---|---|
| TP1 | Cycle complet sur une modification de `README.md` | 20 min | 1 branche, 1 PR, 1 commit fusionné, issue fermée |
| TP2 | Revue croisée : relire la PR d'un coéquipier | 15 min | 2 commentaires utiles, 1 approbation |
| TP3 | Provoquer et résoudre un conflit (§ 8) | 20 min | PR fusionnée après résolution |
| TP4 | Annuler un commit fusionné avec `git revert` | 10 min | `main` revenu à l'état précédent, historique intact |
| TP5 | Créer l'étiquette `v0.1.0` et la Release | 10 min | une Release visible sur GitHub |

## 13. Aide-mémoire

| Je veux… | Commande |
|---|---|
| voir l'état | `git status` |
| voir les changements | `git diff` |
| voir l'historique | `git log --oneline --graph` |
| lister les branches | `git branch -a` |
| changer de branche | `git switch nom` |
| récupérer les changements distants | `git pull` |
| voir les dépôts distants | `git remote -v` |
| me connaître | `git config --list` |
