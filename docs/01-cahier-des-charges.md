# 01 - Cahier des charges

## 1. Contexte et objectif
Un SOC reçoit chaque jour des journaux de connexions de plusieurs milliers de lignes. Les lire à la main est long et peu fiable. Il demande **CyberLog** : un outil qui repère automatiquement les comportements suspects, résume le résultat, et peut collecter des lignes envoyées par d'autres machines.

**Parties prenantes** : l'analyste SOC (utilisateur) ; le responsable SOC (commanditaire, signe la recette) ; l'exploitant (lance le serveur) ; l'équipe de développement ; l'enseignant (client, Product Owner, évaluateur).

**Périmètre** : lecture d'un fichier ; 4 règles de détection ; rapport ; mesure du temps ; options de ligne de commande ; serveur de collecte TCP. **Hors périmètre** : interface graphique, base de données, chiffrement TLS, authentification des clients, envoi d'e-mails.

**Contraintes** : C++17 ; CMake ; Visual Studio 2022 (Windows) et g++ (Linux) ; GitHub et GitHub Actions ; 6 séances de 2 h en binômes ; aucune dépendance externe (mini bibliothèque de tests intégrée).

## 2. Format du journal
Une ligne = un événement : `horodatage;ip;utilisateur;evenement;resultat`.
- `horodatage` : secondes depuis le 01/01/1970 00:00 UTC ; `evenement` : `LOGIN`, `LOGOUT`, `FILE_ACCESS` ou `SUDO` ; `resultat` : `SUCCESS` ou `FAIL`.
- Ligne mal formée : **ignorée et comptée**. Ligne vide : ignorée **sans** être comptée. Fins de ligne Windows et Linux acceptées.

## 3. Règles de détection
| Règle | Condition | Niveau |
|---|---|---|
| Force brute | au moins 5 échecs `LOGIN` de la même IP dans une fenêtre de 60 s (début inclus, fin exclue) ; une alerte par IP | 2 (ELEVEE) |
| Liste noire | un événement vient d'une IP de la liste noire ; une alerte par IP | 3 (CRITIQUE) |
| Hors horaires | un `LOGIN` réussi dont l'heure UTC est `< 7` ou `>= 20` ; une alerte par connexion | 1 (MOYENNE) |
| Succès après échecs | un `LOGIN` réussi de la même IP **moins de 60 s après** la fin d'une rafale de 5 échecs ; une alerte par IP | 3 (CRITIQUE) |

Le seuil (5) et la fenêtre (60 s) sont réglables par `--seuil` et `--fenetre`.

## 4. Format du rapport (sans accent)
```
=== Rapport CyberLog ===
Lignes analysees : 10
Lignes rejetees : 1
Alertes : 4 (Critique=2, Elevee=1, Moyenne=1)
Duree d'analyse : 0.0 ms
--- Detail ---
[CRITIQUE] t=1767254420 ip=203.0.113.7 SuccesApresEchecs : connexion reussie de root depuis 203.0.113.7 juste apres 5 echecs (compte compromis ?)
[CRITIQUE] t=1767254500 ip=203.0.113.66 ListeNoire : adresse IP de la liste noire : 203.0.113.66
[ELEVEE] t=1767254405 ip=203.0.113.7 ForceBrute : 5 echecs de connexion en 60 s depuis 203.0.113.7
[MOYENNE] t=1767236400 ip=10.0.0.5 HorsHoraires : connexion de bob a 3 h UTC (hors horaires)
```
Tri : niveau décroissant, puis horodatage croissant. 20 alertes détaillées au plus ; au-delà : `... (N alertes supplementaires)`.

## 5. Protocole du serveur de collecte
Texte, une commande par ligne, port **5000** par défaut. À la connexion : `CYBERLOG pret`.
| Commande | Réponse |
|---|---|
| `PING` | `PONG` |
| `LOG <ligne>` | `OK` si la ligne est valide, `REJET` sinon |
| `STATS` | `STATS requetes=N` |
| `QUIT` | `BYE`, puis fermeture |
| autre | `ERREUR commande inconnue` |
Toute requête (STATS et QUIT compris) est comptée. Le serveur sert **au plus N clients à la fois** (4 par défaut) grâce à un sémaphore ; le compteur de requêtes est protégé par un mutex.

## 6. Exigences
| ID | Exigence | Type | Critère mesurable | Recette |
|---|---|---|---|---|
| EX-01 | Lire un fichier de logs donné en argument | fonctionnelle | `Lignes analysees : 10` sur `exemple.log` | CR-01 |
| EX-02 | Ignorer et compter les lignes invalides | fonctionnelle | `Lignes rejetees : 1` | CR-01 |
| EX-03 | Détecter la force brute | fonctionnelle | 5 échecs en 59 s : alerte ; en 60 s : aucune | CR-02 à CR-04 |
| EX-04 | Détecter la liste noire | fonctionnelle | `203.0.113.66` : 1 alerte CRITIQUE | CR-05 |
| EX-05 | Détecter les connexions hors horaires | fonctionnelle | `bob` à 03:00 : 1 alerte MOYENNE | CR-06 |
| EX-06 | Trier les alertes | fonctionnelle | CRITIQUE, ELEVEE, MOYENNE | CR-07 |
| EX-07 | Rapport à l'écran ou dans un fichier | fonctionnelle | 2e argument : fichier créé, écran vide ; limite de 20 | CR-08, CR-09 |
| EX-08 | Analyser 100 000 lignes en moins de 2 s | performance | `Duree d'analyse` < 2000 ms en Release | CR-14 |
| EX-09 | Fichier introuvable | fonctionnelle | message sur `std::cerr`, code 1 | CR-10 |
| EX-10 | Fichier vide | fonctionnelle | 0 ligne, 0 alerte, code 0 | CR-11 |
| EX-11 | Fins de ligne Windows ou Linux | compatibilité | même rapport avec `crlf.log` | CR-12 |
| EX-12 | Alerter d'un succès juste après une force brute | fonctionnelle | alerte CRITIQUE `SuccesApresEchecs` sur `exemple.log` | CR-15 |
| EX-13 | Régler seuil et fenêtre (`--seuil`, `--fenetre`) | fonctionnelle | `--seuil 3 --fenetre 30` change le résultat ; valeur invalide : code 1 | CR-16 |
| EX-14 | Recevoir des lignes par le réseau | fonctionnelle | `PING` → `PONG` ; `LOG` valide → `OK` ; invalide → `REJET` | CR-17, CR-18 |
| EX-15 | Compter exactement les requêtes de 4 clients simultanés | fiabilité | `rafale 4 20000` : `STATS requetes=80005` | CR-19 |

## 7. Cybersécurité et RGPD
Un journal de connexions contient des **données personnelles** (adresse IP, identifiant d'utilisateur) : le RGPD s'applique. Ce que l'équipe doit savoir et appliquer :
- **Finalité et minimisation** : on analyse les journaux pour la **sécurité**, on ne collecte que les champs nécessaires (le format ne contient ni mot de passe ni contenu).
- **Durée de conservation** : la CNIL recommande de conserver les journaux de sécurité **de six mois à un an** (recommandation sur la journalisation, délibération n° 2021-122 du 14 octobre 2021). CyberLog ne supprime rien : la politique de conservation relève de l'exploitant.
- **Intégrité et confidentialité** : les fichiers de journaux et les rapports doivent être accessibles aux seules personnes habilitées ; le rapport cite des IP et des identifiants.
- **Architecture de journalisation** : le guide de l'ANSSI « Recommandations de sécurité pour l'architecture d'un système de journalisation » (v2.0, 28/01/2022) recommande notamment de centraliser les journaux et d'horodater de façon fiable. Notre serveur de collecte en est une **maquette pédagogique**.
- **Limites de la maquette** (à dire à l'oral) : le protocole est **en clair** (pas de TLS), **sans authentification** ; un attaquant pourrait envoyer de fausses lignes. En production : TLS, authentification mutuelle, journalisation d'intégrité.
- **Sources** : [CNIL, recommandation relative aux mesures de journalisation](https://www.cnil.fr/fr/la-cnil-publie-une-recommandation-relative-aux-mesures-de-journalisation) ; [ANSSI, architecture d'un système de journalisation](https://cyber.gouv.fr/sites/default/files/2022/01/anssi-guide-recommandations_securite_architecture_systeme_journalisation.pdf).

## 8. Risques du projet
| Risque | Probabilité | Impact | Parade |
|---|---|---|---|
| GitHub ou le réseau indisponible | moyenne | élevé | dépôt de départ complet, aucune dépendance externe |
| Conflits Git | élevée | moyen | petites branches, `git pull` régulier, revues croisées |
| Retard sur un sprint | moyenne | moyen | stories bonus sacrifiables ; stories « fournies » pour rattraper |
| Mesures de performance faussées | moyenne | moyen | Release, 3 mesures, médiane |
| Absence d'un membre | moyenne | moyen | rôles tournants, tous connaissent le code |
| Sockets et pare-feu (Windows) | moyenne | moyen | tester sur `127.0.0.1`, autoriser l'application au pare-feu |
