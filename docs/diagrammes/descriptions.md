# Les diagrammes de CyberLog : description textuelle et diagrammes à compléter

Le dossier de conception contient **tous** les diagrammes de ce fichier. Chaque diagramme existe en deux versions (sauf `uml-classes-evolution`, qui n'existe qu'en version complète : c'est un diagramme de réflexion, sans exercice) :

- `<nom>.png` : la version **complète** (réservée au dépôt de correction de l'enseignante ; elle vous la montre après la revue) ;
- `<nom>-a-completer.png` : la version dont des éléments sont remplacés par `???`. Vous la complétez **sur papier** (impression A4) **ou dans Visual Paradigm** (facultatif), puis vous photographiez ou exportez le résultat dans `docs/diagrammes/`.

**Chaque diagramme est aussi décrit par un texte**, ci-dessous. Ce texte vous aide à compléter un diagramme à trous : il dit ce qu'on doit y trouver. Il aide aussi à l'expliquer à l'oral.

## Qui complète quoi ?

| Moment | Diagrammes à compléter |
|---|---|
| **Séance 1, tous ensemble (20 min)** : diagrammes de cadrage | cas d'utilisation, exigences, déploiement de la CI, blocs (SysML) |
| Story **US-01 et US-02** (journal) | `etat-ligne-journal`, `uml-sequence` |
| Story **US-03** (force brute) | `etat-force-brute-ip`, `uml-classes` |
| Story **US-04 et US-10** (liste noire, CI) | `etat-execution-ci`, `etat-pull-request`, `etat-fichier-git` |
| Story **US-05** (hors horaires) | `sysml-etats`, `uml-activite` |
| Story **US-06** (rapport) | `sysml-ibd`, `etat-user-story` |
| Story **US-11** (succès après échecs) | `uml-activite` (la nouvelle règle) |
| Story **US-13** (threads, mutex, sémaphore) | `etat-thread`, `uml-sequence-parallele` |
| Story **US-14** (serveur) | `uml-sequence-serveur`, `uml-deploiement-reseau`, `etat-connexion-client` |

Un binôme complète **2 ou 3** diagrammes, liés à sa story. Les autres diagrammes lui sont fournis complets : il les lit et les range dans le dossier de conception. À la soutenance, vous expliquez **ceux de votre binôme**.

## Diagrammes de cadrage

### `uml-cas-utilisation` : qui fait quoi avec le système ?
Quatre acteurs entourent le système CyberLog : l'**analyste SOC** (il analyse un fichier et produit le rapport), **GitHub Actions** (il compile et teste), la **machine cliente** (elle envoie des lignes de journal), l'**exploitant** (il consulte les statistiques du serveur). Le cas « Analyser un fichier de logs » **inclut** (`«include»`) la lecture du journal et les quatre règles de détection. « Enregistrer le rapport dans un fichier » **étend** (`«extend»`) « Produire le rapport » : c'est une option.
*À retenir : une flèche pleine relie un acteur à un cas ; une flèche pointillée relie deux cas.*

### `sysml-exigences` : que doit garantir le système, et qui le prouve ?
Une exigence racine (REQ-0 : détecter les comportements suspects) se décompose en 15 exigences EX-01 à EX-15. Chaque exigence porte son texte et le **cas de recette qui la vérifie** (`verifiedBy`). Chaque exigence est **satisfaite** (`«satisfy»`) par un bloc : Journal, Détection, Rapport, Programme ou Serveur.
*À retenir : une exigence sans cas de recette n'est pas vérifiable.*

### `uml-deploiement-ci` : où tournent la compilation, les tests et la documentation ?
Le poste de l'étudiant envoie son code sur le dépôt GitHub (`git push`, pull request). Le dépôt déclenche le fichier `ci.yml`, qui lance trois jobs : un runner Ubuntu (g++), un runner Windows (MSVC) et un job de documentation (Doxygen). Les résultats (rapports, documentation HTML) sont conservés comme artefacts. Un tag `v*` déclenche `release.yml`, qui publie `cyberlog.exe`.

### `sysml-bdd` : de quoi le système est-il fait ?
Le bloc `CyberLog` **contient** (losange plein) un lecteur de journal, un détecteur, un générateur de rapport, un chronomètre et, en option, un serveur de collecte. Il porte les valeurs de configuration : seuil de 5 échecs, fenêtre de 60 s, plage horaire 7 h à 20 h, port 5000, 4 places.

## Structure et enchaînements

### `uml-classes` : quels modules et quelles données ?
Le programme `cyberlog` utilise les modules Journal, Détection, Rapport et la classe Chrono. Journal produit des `LogEntry` ; Détection les lit et produit des `Alerte` ; Rapport lit les `Alerte`. Le serveur utilise le module Protocole, un `CompteurProtege` (mutex) et un `Semaphore`. Protocole appelle `lireLigne` pour valider les lignes `LOG`.

### `uml-classes-evolution` : et si les règles devenaient des classes ?
Diagramme **facultatif**, pour aller plus loin : il n'est pas à compléter et ne correspond pas au code livré. Une classe abstraite `Regle` impose `detecter(entrees)` et `nom()`. Quatre classes filles (`RegleForceBrute`, `RegleListeNoire`, `RegleHorsHoraires`, `RegleSuccesApresEchecs`) la réalisent ; une cinquième, `RegleNouvelle`, montre comment ajouter une règle. Une classe `Analyseur` possède une liste de règles et les applique toutes, sans connaître leur nature (polymorphisme). L'`Alerte` reste une simple structure produite par chaque règle.
*À retenir : ajouter une règle revient à écrire une classe fille, sans modifier l'`Analyseur`. Aujourd'hui (code livré), il faut écrire une fonction et modifier `analyser`.*

### `sysml-ibd` : qu'est-ce qui circule entre les blocs ?
Le fichier fournit des lignes de texte au lecteur ; le lecteur envoie des entrées au détecteur ; le détecteur envoie des alertes au générateur ; le chronomètre envoie la durée au générateur ; le générateur écrit le texte du rapport. Le nombre de lignes rejetées va aussi au générateur.

### `uml-sequence` : dans quel ordre s'exécutent les appels ?
L'analyste lance `cyberlog exemple.log`. `main` demande la lecture au Journal (`lireFlux`, qui appelle `lireLigne` pour chaque ligne), crée le chronomètre, appelle `analyser`, relit le chronomètre, puis appelle `ecrireRapport`. `analyser` applique les quatre règles, puis trie.

### `uml-activite` : quel est l'algorithme, erreurs comprises ?
Vérifier les arguments (usage si pas de fichier, code 1), ouvrir le fichier (erreur si impossible, code 1), lire le journal, lancer les **quatre** règles, trier, puis écrire le rapport dans un fichier (2e argument) ou à l'écran.

### `sysml-etats` : quels états traverse le programme ?
VérificationArguments, OuvertureFichier, LectureJournal, Analyse, EcritureRapport, puis Terminé (code 0). Deux états d'erreur, ErreurUsage et ErreurFichier, terminent avec le code 1.

## Machines à états

### `etat-ligne-journal` : valide, rejetée ou ignorée ?
Une ligne est lue, nettoyée de son `\r`. Si elle est vide, elle est **ignorée sans être comptée**. Sinon elle est découpée : si elle n'a pas 5 champs valides, elle est **rejetée et comptée** ; sinon elle devient une `LogEntry` valide.

### `etat-user-story` : quel cycle de vie pour une story ?
Backlog, puis Prête (critères écrits et story estimée), Dans le sprint, En cours, En revue (pull request), Terminée (CI verte et une approbation). Une story peut retourner de la revue vers En cours, ou du sprint vers le backlog.

### `etat-pull-request` : quel cycle de vie pour une pull request ?
Brouillon, Ouverte (CI en cours), CI rouge, En revue, Approuvée, Fusionnée ou Fermée sans fusion. Un push corrige une CI rouge ; une demande de changements renvoie la pull request à l'état Ouverte.

### `etat-fichier-git` : quelle commande change l'état d'un fichier ?
Non suivi, Indexé (`git add`), Inchangé (`git commit`), Modifié (modification du fichier). `git restore` annule, `git restore --staged` désindexe.

### `etat-execution-ci` : pourquoi une coche verte ou une croix rouge ?
En attente, Configuration (cmake), Compilation, Tests. Une erreur à n'importe quelle étape donne Échec (croix rouge) ; si 100 % des tests passent, Succès (coche verte).

### `etat-force-brute-ip` : comment l'algorithme décide-t-il d'alerter ?
Pour une IP : Aucun échec récent, puis Comptage (1 à 4 échecs dans la fenêtre), puis Alerte émise au 5e échec dans [t, t+60[. Les échecs trop anciens sont oubliés. Les échecs suivants n'émettent pas de deuxième alerte.

### `etat-thread` : quand un thread attend-il ?
Créé, En exécution, Bloqué quand il attend un mutex ou une place de sémaphore, puis Terminé. Le thread principal attend la fin avec `join()`.

### `etat-connexion-client` : que devient une connexion sur le serveur ?
Acceptée par `accept()`, En attente d'une place (sémaphore), Servie (message `CYBERLOG pret`, puis une réponse par ligne reçue), Fermée sur `QUIT` ou départ du client. La place est alors rendue.

## Threads et réseau

### `uml-sequence-parallele` : que fait chaque thread, et quand rejoint-il `main` ?
`main` lance quatre threads, un par règle. Les quatre calculent en parallèle, puis chacun termine avec `join()`. `main` fusionne les quatre vecteurs et trie.

### `uml-sequence-serveur` : que se passe-t-il pour un client ?
Le client se connecte ; `accept()` crée une connexion ; un thread prend la place (`acquerir`), envoie l'accueil, répond à chaque ligne en appelant `repondre`, qui incrémente le compteur sous mutex ; sur `QUIT` le thread répond `BYE`, ferme et rend la place (`liberer`).

### `uml-deploiement-reseau` : où est chaque élément ?
Deux machines clientes envoient du TCP vers le port 5000. Le pare-feu doit laisser passer ce port. Le serveur contient le programme, le sémaphore (au plus N clients servis) et le compteur protégé par un mutex.

### `thread-data-race`, `thread-mutex`, `thread-semaphore` : trois chronologies
- **Data race** : deux threads lisent `total` (5) en même temps, calculent 6 chacun, écrivent 6 : un ajout est perdu.
- **Mutex** : le second thread attend que le premier ait fini ; `total` vaut 7.
- **Sémaphore** : 5 voitures, 2 places ; les voitures passent par vagues de 2 (600 ms au total).

### `gantt` : quand fait-on quoi ?
Les 6 séances (8/01, 15/01, 19/01, 22/01 « S3 bis », 26/01, 29/01), les deux sprints (S1 + S2, puis S3 + S3 bis + S4) et les soutenances de la séance S5.
