# 03 - Dossier de conception (à compléter par le groupe)

Ce dossier répond à : **comment est construit le système ?** Il contient **tous** les diagrammes du projet, chacun avec quelques phrases d'explication. Les diagrammes à compléter sont dans `diagrammes/` (`-a-completer.png`), décrits dans `diagrammes/descriptions.md`. Papier ou Visual Paradigm : à votre choix.

## 1. Qui complète quoi
| Diagramme | Fichier | Fait par | Fait ? | Explication (2 à 3 phrases) |
|---|---|---|---|---|
| Cas d'utilisation | `uml-cas-utilisation` | tout le groupe, S1 | | |
| Exigences | `sysml-exigences` | tout le groupe, S1 | | |
| Déploiement de la CI | `uml-deploiement-ci` | tout le groupe, S1 | | |
| Blocs | `sysml-bdd` | tout le groupe, S1 | | |
| Séquence | `uml-sequence` | binôme US-01/US-02 | | |
| États : ligne du journal | `etat-ligne-journal` | binôme US-01/US-02 | | |
| Classes | `uml-classes` | binôme US-03 | | |
| États : force brute d'une IP | `etat-force-brute-ip` | binôme US-03 | | |
| États : exécution de la CI | `etat-execution-ci` | binôme US-10 | | |
| États : pull request | `etat-pull-request` | binôme US-04 | | |
| États : fichier Git | `etat-fichier-git` | binôme US-04 | | |
| Activité | `uml-activite` | binômes US-05 et US-11 | | |
| États du programme | `sysml-etats` | binôme US-05 | | |
| Blocs internes | `sysml-ibd` | binôme US-06 | | |
| États : user story | `etat-user-story` | binôme US-06 | | |
| États : thread | `etat-thread` | binôme US-13 | | |
| Séquence des threads | `uml-sequence-parallele` | binôme US-13 | | |
| Séquence du serveur | `uml-sequence-serveur` | binôme US-14 | | |
| Déploiement réseau | `uml-deploiement-reseau` | binôme US-14 | | |
| États : connexion cliente | `etat-connexion-client` | binôme US-14 | | |
| Gantt | `gantt` | groupe | | |

## 2. Découpage en modules
Listez les modules (fichiers de `src/`), leur responsabilité et ce dont ils dépendent.

## 3. Algorithmes
Expliquez **avec vos mots** : lecture d'une ligne ; force brute ; succès après échecs ; tri ; analyse parallèle ; serveur.

## 4. Gestion des erreurs
Quelle réaction pour : aucun argument, fichier introuvable, ligne invalide, commande réseau inconnue ?

## 5. Stratégie de test
Quels tests unitaires, d'intégration, de concurrence ? Pourquoi les cas limites ?

## 6. Décisions de conception
| N° | Décision | Alternatives écartées | Raison |
|---|---|---|---|

## 7. Mutex et sémaphore
Expliquez la différence avec vos mots et donnez l'exemple du projet.
