# Guide : le serveur de collecte (US-14, séance S4 du 26/01)

Le code est **fourni** (branche `fourni/US-14-serveur-tcp`) : `app/serveur.cpp`, `src/protocole.h`, `outils/client.cpp`, `outils/rafale.cpp`. Votre travail : **compiler, lancer, dialoguer, mesurer, expliquer**. Diagrammes : `uml-sequence-serveur`, `uml-deploiement-reseau`, `etat-connexion-client`.

## 1. Le protocole (texte, port 5000)
| Vous envoyez | Réponse |
|---|---|
| (connexion) | `CYBERLOG pret` |
| `PING` | `PONG` |
| `LOG 1767254405;203.0.113.7;root;LOGIN;FAIL` | `OK` |
| `LOG abc` | `REJET` |
| `STATS` | `STATS requetes=N` |
| `QUIT` | `BYE`, puis fermeture |
| autre | `ERREUR commande inconnue` |
Toute requête est comptée, `STATS` et `QUIT` compris.

## 2. Fiche d'expérience 1 : dialoguer
1. Terminal 1 : `serveur` (port 5000, 4 places). Terminal 2 : `client` (adresse `127.0.0.1`, port 5000).
2. Envoyez `PING`, une ligne `LOG` valide, `LOG abc`, `HELLO`, `STATS`, `QUIT`. Notez les réponses.
3. Combien de requêtes `STATS` annonce-t-il ? Pourquoi ce nombre ?

## 3. Fiche d'expérience 2 : la rafale
1. `serveur 5000`, puis `rafale 4 20000 5000` : 4 clients × 20 000 messages + 5 requêtes (PING, STATS, QUIT...).
2. **Prédisez** la réponse. Attendu : `STATS requetes=80005`. Le programme `rafale` compare et signale un écart.
3. **Arrêtez** le serveur. Lancez `serveur_sans_mutex 5000` (même code source, compilé avec `SANS_MUTEX`), puis la même rafale. Le total est **inférieur** (exemple : 79967) et change à chaque exécution.
4. **Expliquez** : le compteur n'est plus protégé, des ajouts sont perdus (data race), sans aucune erreur visible.
5. Test automatique : `Protocole.LeCompteurProtegeResisteAuxThreads`.

## 4. Fiche d'expérience 3 : le sémaphore
Lancez `serveur 5000 1` (une seule place), connectez deux `client` : le second reçoit `CYBERLOG pret` seulement quand le premier envoie `QUIT`. Expliquez avec `etat-connexion-client.png`.

## 5. Windows
Le pare-feu peut demander d'autoriser `serveur.exe` : acceptez pour les réseaux privés. Utilisez `127.0.0.1`. Si le port est occupé : `serveur 5001`.

## 6. Cybersécurité (à dire à l'oral)
Le protocole est **en clair** et **sans authentification** : n'importe qui peut envoyer de fausses lignes. En production : TLS, authentification, limitation du débit, journalisation d'intégrité (ANSSI, guide sur l'architecture d'un système de journalisation). Voir `01-cahier-des-charges.md`, § 7.
