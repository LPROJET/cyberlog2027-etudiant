# Présentation du mini-projet Cyber et planning

## 1. Le projet en cinq lignes
Un centre de supervision de sécurité (SOC), le **client**, vous demande **CyberLog** : un programme C++ qui lit un **journal de connexions**, repère des comportements suspects (**force brute**, **adresse IP de la liste noire**, **connexion hors horaires**, **succès après des échecs**), produit un **rapport d'alertes** avec une mesure de son temps d'exécution, et peut **recevoir des lignes de journal par le réseau** (serveur TCP).

**Le code est volontairement court.** On évalue d'abord : analyser un besoin, planifier, travailler en équipe agile avec Git et GitHub, modéliser, tester, intégrer en continu, documenter (Doxygen), recetter, mesurer, et expliquer ce qu'on a fait.

## 2. Organisation
- **Un groupe = une équipe projet = un dépôt GitHub** de l'organisation LPROJET. Groupe G23B : 3 binômes (B1 à B3). Groupe G14B : 4 binômes (B1 à B4). Dans un binôme, un pilote et un copilote échangent les rôles toutes les 30 minutes.
- **Product Owner : l'enseignant.** Il porte le besoin, ordonne le backlog et accepte les stories.
- **Scrum Master : un binôme différent à chaque séance** (il anime le point de séance et tient le Kanban). Tout le monde code, le Scrum Master compris.
- **Revue** : la pull request d'un binôme est relue par le **binôme suivant** (anneau B1 → B2 → B3 → B1).
- **Git en console** partout (`git clone`, `git switch -c`, `git add`, `git commit`, `git push`) ; Visual Studio sert à ouvrir le dossier (*Fichier → Ouvrir un dossier*), compiler et déboguer (Code::Blocks est possible : voir la fiche `fiche-codeblocks-cyberlog`).
- Les élèves en attente d'un passage à la soutenance **restent dans la salle**.

## 3. Planning : du 5 janvier au 5 février
| Séance | Date | Sprint | Contenu |
|---|---|---|---|
| Lancement | mar. 5/01 | - | Cours commun de 1 h (présentation, méthode, test d'abord), puis séance de 2 h : poste prêt, Git et GitHub, premier test ; **constitution des binômes** en fin de séance |
| S1 | ven. 8/01 | 1 | Backlog et estimation, distribution des stories par binôme (selon le niveau), diagrammes de cadrage (collectifs), mini-leçon Doxygen, premier test, tests de la première story |
| S2 | ven. 15/01 | 1 | Stories du sprint 1, revue **R1** (non notée), rétrospective |
| S3 | mar. 19/01 | 2 | Stories du sprint 2 : US-05, US-06 codées ; US-11 intégrer et expliquer |
| S3 bis | ven. 22/01 | 2 | US-13 (threads, mutex, sémaphore, ThreadSanitizer), après le cours commun du 19/01 |
| S4 | mar. 26/01 | 2 | US-14 (serveur), revue **R2** (non notée), dossier de conception, Doxygen |
| S5 | ven. 29/01 | - | **Soutenances** : 10 min par étudiant, en français, page personnelle notée, page commune du binôme conservée |

Le sprint 1 compte 2 séances (S1 + S2), le sprint 2 en compte 3 (S3, S3 bis, S4). Les mardis 5/01, 19/01 et 26/01 comportent aussi 1 h de cours commun. Les **accompagnements du mercredi** (6, 13, 20 et 27/01, puis 3/02) durent 1 h par groupe, **en dehors du projet** et sans code : Scrum (6/01), programmation concurrente (13/01), API REST, JWT et sécurité (20/01), Docker en lecture (27/01), IA agentique et n8n (3/02). Deux séances bonus **facultatives et non notées** ont lieu les 2/02 (récapitulatif et ouverture à la programmation orientée objet) et 5/02 (Docker en autonomie).

## 4. Backlog en un coup d'œil
14 stories : 10 stories obligatoires (26 points) et 4 stories bonus (11 points) (voir `04-backlog.md`).

## 5. Règles du jeu
**Definition of Ready** : story comprise, critères écrits et testables, estimée, assez petite pour un sprint.

**Definition of Done** :
1. le projet compile **sans avertissement** ;
2. les tests passent en local **et** dans la CI ;
3. le code public est commenté en **Doxygen** ;
4. la pull request est relue et approuvée par le binôme suivant ;
5. l'issue est fermée par la PR et la carte est dans *Terminé* ;
6. le Product Owner a **accepté** la story.

**Règles Git** : jamais de commit direct sur `main` ; une branche par story ; une PR par story ; messages `type: description (US-xx)`.

## 6. Arborescence du dépôt
```
cyberlog2027-.../
├─ README.md   CMakeLists.txt   Doxyfile
├─ .github/        (CI, modèles de PR et d'issues)
├─ src/            (modules : journal, détection, rapport, threads, protocole...)
├─ app/            (main.cpp = cyberlog ; serveur.cpp)
├─ outils/         (generateur, banc_essai, demo_threads, client, rafale)
├─ tests/          (mini_test.h + tests)
├─ data/           (journaux d'exemple et de recette)
└─ docs/           (cahier des charges, analyse, conception, recette, guides, diagrammes)
```

## 7. Évaluation
Soutenance orale individuelle de 10 minutes, avec une page commune au binôme (conservée) et une **page personnelle** (notée). Poids : **C01 30 %, C03 20 %, C08 25 %, C10 25 %**. Les revues R1 et R2 ne sont pas notées : elles situent votre niveau (1 à 4) et donnent lieu à un échange oral.
