# Guide des séances (version étudiante) : du 5 janvier au 5 février

Le mini-projet Cyber est fait en **2 sprints** : sprint 1 (S1, S2) et sprint 2 (S3, S3 bis, S4), puis les soutenances (S5). Chaque séance de 2 h commence par le **point de séance** (10 min, mené par le Scrum Master du jour : fait / à faire / blocages) et se termine par les 20 dernières minutes (fusions, Kanban, diagrammes à jour). Le code est court : lisez les fiches `docs/stories/US-xx.md`.

| Date | Séance | Sprint | Objectif |
|---|---|---|---|
| Mar. 5/01 | Cours 1 h + séance 2 h | avant le sprint 1 | présentation, Visual Studio (ou Code::Blocks), Git, GitHub, premier test (TDD), **constitution des binômes** |
| Mer. 6/01 | Accompagnement 1 h | - | Scrum : rôles, événements, Kanban |
| Ven. 8/01 | **S1** | 1 | analyse, backlog, répartition, conception, Doxygen, premier test |
| Mer. 13/01 | Accompagnement 1 h | - | programmation concurrente |
| Ven. 15/01 | **S2** | 1 | stories du sprint 1, revue R1, rétrospective |
| Mar. 19/01 | Cours 1 h + **S3** | 2 | threads, mutex, sémaphore ; US-05, US-06, intégrer US-11 |
| Mer. 20/01 | Accompagnement 1 h | - | API REST, JWT, sécurité (OWASP) |
| Ven. 22/01 | **S3 bis** | 2 | US-13 (threads, mutex, sémaphore), ThreadSanitizer |
| Mar. 26/01 | Cours 1 h + **S4** | 2 | sockets ; US-14, revue R2, dossier de conception, Doxygen |
| Mer. 27/01 | Accompagnement 1 h | - | Docker (lecture) |
| Ven. 29/01 | **S5** | - | soutenances |
| Mar. 2/02 | Séance bonus (facultative) | - | récapitulatif et ouverture POO |
| Mer. 3/02 | Accompagnement 1 h | - | IA agentique, n8n |
| Ven. 5/02 | Séance bonus (facultative) | - | Docker en autonomie |

Les mercredis sont des séances d'accompagnement **en dehors du projet** : elles ne comptent pas dans les sprints, et les documents du jour se lisent aussi sans connexion Internet (PDF, quiz en HTML).

## Avant le 5/01
Installer Visual Studio 2022 (C++ et CMake) **ou** Code::Blocks (fiche `fiche-codeblocks-cyberlog`), Git, et créer un compte GitHub. Lire `docs/00-presentation-et-planning.md`. Le guide `guide-poste-pret` vérifie le poste étape par étape.

## Mardi 5/01 - Lancement
1. **Cours (1 h)** : le projet, les rôles, Visual Studio, Git et GitHub, le test d'abord (TDD).
2. **Séance (2 h)** : poste prêt, premier clone, premier test, premier commit ; questionnaire de présentation ; **constitution des binômes** en fin de séance.
**Livrables** : poste prêt, premier commit poussé, binômes constitués.

## S1 - Analyse, backlog, conception (vendredi 8/01)
| Durée | Activité |
|---|---|
| 0:00 (5 min) | accueil, point de séance |
| 0:05 (10 min) | rattrapage Git / Visual Studio pour ceux qui en ont besoin |
| 0:15 (15 min) | backlog : lire et estimer les stories avec le Product Owner |
| 0:30 (10 min) | distribution des stories par binôme |
| 0:40 (10 min) | conception : diagrammes de cadrage |
| 0:50 (10 min) | pause |
| 1:00 (15 min) | mini-leçon Doxygen : commenter une fonction |
| 1:15 (15 min) | premier test « à trous » complété |
| 1:30 (20 min) | tests de la première story |
| 1:50 (10 min) | bilan et Kanban |

**Livrables** : dépôt prêt, Kanban, backlog estimé, stories réparties, diagrammes de cadrage, premier test.

## S2 - Sprint 1 (15/01)
Chaque binôme code sa story (US-01 à US-04, US-10) : **test d'abord**, commit par petite étape, PR relue par le binôme suivant. **Revue R1** (non notée) : le Product Owner vous situe (niveaux 1 à 4) et pose des questions. **Rétrospective** : commencer / arrêter / continuer, une action décidée.
**Livrables** : stories du sprint 1 fusionnées, 2 ou 3 diagrammes du binôme.

## S3 - Sprint 2, début (19/01)
Planning du sprint 2. US-05 et US-06 : codées. **US-11 : intégrer et expliquer** (`guide-branches-et-todo.md`, § 2). Diagrammes liés à la story.
**Livrables** : US-05, US-06 et US-11 fusionnées ; `Integration.*` à jour (4 alertes).

## S3 bis - Sprint 2, milieu (vendredi 22/01)
**US-13** : le cours commun du 19/01 a présenté threads, mutex et sémaphore. Lisez le code, lancez `demo_threads`, **prédisez puis observez** (`guide-threads-mutex-semaphore.md`) ; ThreadSanitizer. Le Scrum Master est celui de la S3.
**Livrables** : US-13 fusionnée, fiche d'expérience remplie, diagramme des threads du binôme.

## S4 - Sprint 2, fin (26/01)
1. **US-14** : lancer le serveur, `client`, `rafale` ; comparer `serveur` et `serveur_sans_mutex` (`guide-serveur-tcp.md`).
2. **Revue R2** (non notée).
3. **Doxygen** (`guide-doxygen.md`) : documentation générée, aucun avertissement.
4. **Dossier de conception** complet, recette jouée, rétrospective.
**Livrables** : projet complet, dossier de conception, recette signée, page personnelle de soutenance préparée.

## S5 - Soutenances (29/01)
10 minutes par étudiant, en français. Votre **page personnelle** résume votre contribution : story, tests, un diagramme, une décision de conception, une difficulté. Les élèves en attente restent dans la salle. Poids : C01 30 %, C03 20 %, C08 25 %, C10 25 %.

## Si vous êtes en retard
Dites-le au point de séance. Les stories bonus (US-09, US-12) sont les premières à sacrifier ; les stories « fournies » rattrapent le retard.
