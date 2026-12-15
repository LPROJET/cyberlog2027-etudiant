# Guide des séances (version étudiante) : 6 séances de 2 h, 2 sprints

Chaque séance commence par le **point de séance** (10 min, mené par le Scrum Master du jour : fait / à faire / blocages) et se termine par les 20 dernières minutes (fusions, Kanban, diagrammes à jour). Le code est court : lisez les fiches `docs/stories/US-xx.md`.

| Séance | Date | Sprint | Objectif |
|---|---|---|---|
| S1 | 8/01 | 1 | analyse, backlog, dépôt, répartition, diagrammes de cadrage |
| S2 | 15/01 | 1 | stories du sprint 1, revue R1, rétrospective |
| S3 | 19/01 | 2 | US-05, US-06, intégrer US-11 |
| S3 bis | 22/01 | 2 | US-13 (threads, mutex, sémaphore) |
| S4 | 26/01 | 2 | US-14, revue R2, dossier de conception, Doxygen |
| S5 | 29/01 | - | soutenances |

## Avant la S1
Installer Visual Studio 2022 (C++ et CMake), Git, un compte GitHub. Lire `docs/00-presentation-et-planning.md`.

## S1 - Analyse, backlog, dépôt (8/01)
1. **Dépôt (15 min)** : un membre crée le dépôt depuis le modèle dans LPROJET ; tous clonent (`guide-git-github.md`, § 3), ouvrent le dossier dans Visual Studio, compilent, lancent `tests_unitaires`.
2. **Analyse (30 min)** : lisez `docs/01-cahier-des-charges.md`, répondez aux questions sur l'extrait de journal, complétez les exigences.
3. **Backlog et répartition (30 min)** : estimez les stories, ordonnez-les avec le Product Owner, **répartissez-les par binôme** selon le niveau.
4. **Diagrammes de cadrage, collectifs (20 min)** : complétez ensemble cas d'utilisation, exigences, déploiement de la CI, blocs.
5. **Première story (15 min)** : branche, premier test « à trous » complété.
**Livrables** : dépôt prêt, Kanban, backlog estimé, 4 diagrammes de cadrage.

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
