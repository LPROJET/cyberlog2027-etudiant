# 06 - Cahier de recette (à rédiger et à jouer)

Rédigez l'**attendu avant** d'exécuter, puis copiez l'**obtenu** de l'écran. Rejouez en Release. Lire le code retour : `echo %ERRORLEVEL%` (cmd), `echo $LASTEXITCODE` (PowerShell), `echo $?` (bash).

| ID | Exigence | Objectif | Commande | Attendu | Obtenu | Statut | Test automatique lié |
|---|---|---|---|---|---|---|---|
| CR-01 | EX-01, EX-02 | Lire l'exemple | `cyberlog data/exemple.log` | | | | |
| CR-02 | EX-03 | Force brute | | | | | |
| CR-03 | EX-03 | 5 échecs en 59 s | `data/limite_59.log` | | | | |
| CR-04 | EX-03 | 5 échecs en 60 s | `data/limite_60.log` | | | | |
| CR-05 | EX-04 | Liste noire | | | | | |
| CR-06 | EX-05 | Hors horaires | | | | | |
| CR-07 | EX-06 | Tri | | | | | |
| CR-08 | EX-07 | Limite de 20 alertes | `data/beaucoup_alertes.log` | | | | |
| CR-09 | EX-07 | Rapport dans un fichier | | | | | |
| CR-10 | EX-09 | Fichier introuvable | | | | | |
| CR-11 | EX-10 | Fichier vide | `data/vide.log` | | | | |
| CR-12 | EX-11 | Fins de ligne Windows | `data/crlf.log` | | | | |
| CR-13 | EX-09 | Sans argument | | | | | |
| CR-15 | EX-12 | Succès après échecs | | | | | |
| CR-17 | EX-14 | Dialogue réseau | `serveur`, `client` | | | | |
| CR-19 | EX-15 | 4 clients simultanés | `rafale 4 20000` | | | | |
| CR-20 | EX-15 | Sans mutex | `serveur_sans_mutex` | | | | |

Pour chaque KO : issue `bug` (étapes, attendu, obtenu), test qui échoue, correction, cas rejoué.
