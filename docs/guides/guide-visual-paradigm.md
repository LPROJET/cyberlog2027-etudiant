# Guide : modéliser CyberLog (UML et SysML), sur papier ou avec Visual Paradigm

**Visual Paradigm est facultatif.** Chaque binôme choisit : **papier** (impression A4 des diagrammes `-a-completer.png`, que l'on complète au stylo puis photographie) **ou** Visual Paradigm. Dans les deux cas, le résultat va dans `docs/diagrammes/` et s'accompagne de quelques phrases d'explication (voir `docs/diagrammes/descriptions.md`).

**Qui complète quoi** : les 4 diagrammes de cadrage (cas d'utilisation, exigences, déploiement de la CI, blocs) se complètent **ensemble en S1** ; ensuite chaque binôme complète **2 ou 3** diagrammes liés à sa story (tableau dans `docs/03-conception.md`, § 2). Au total, le projet compte **24 images** (voir `docs/diagrammes/descriptions.md`). Il y a aussi trois diagrammes pour US-14 : `uml-sequence-serveur`, `uml-deploiement-reseau`, `etat-connexion-client`.


Les images de référence sont dans `docs/diagrammes/` du dépôt (`uml-*.png`, `sysml-*.png`). **Vous devez les refaire vous-mêmes dans Visual Paradigm** : ce guide dit quoi dessiner, avec quels éléments, et ce qu'il faut comprendre. Les menus changent un peu d'une version à l'autre ; si un libellé diffère, cherchez-le dans la barre d'outils du diagramme.

> Les types de diagrammes SysML dépendent de l'édition de Visual Paradigm de votre établissement. Si SysML n'est pas disponible, dessinez les exigences et les blocs avec les éléments UML (classes avec stéréotypes `«requirement»` et `«block»`) en le précisant dans votre dossier.

## 1. Mise en route
1. *Projet → Nouveau projet* : nom `CyberLog`. Enregistrer sous `docs/modeles/cyberlog.vpp` **dans le dépôt Git**.
2. *Diagramme → Nouveau* (ou clic droit dans le navigateur de modèle → *Nouveau diagramme*) puis choisir le type. Nommer chaque diagramme comme dans le tableau du § 2.
3. **Une seule personne modifie le fichier `.vpp` à la fois** (c'est un fichier binaire : Git ne sait pas fusionner deux versions). On l'annonce au point de séance, on commite, on pousse, puis la personne suivante fait `git pull`.
4. **Export** : clic droit sur le fond du diagramme → *Exporter* (ou menu *Fichier → Exporter*) → *Diagramme en image* → PNG. Placer l'image dans `docs/diagrammes/` avec le nom indiqué.
5. Règles de lisibilité : un message principal par diagramme ; 7 éléments environ à l'écran ; noms identiques à ceux du code ; pas de croisements inutiles.

## 2. Les diagrammes à produire (9 de base, 8 diagrammes d'états, 3 diagrammes pour threads et réseau)

| N° | Fichier à exporter | Type Visual Paradigm | Complété par | Question à laquelle il répond |
|---|---|---|---|---|
| 1 | `uml-cas-utilisation.png` | UML : diagramme de cas d'utilisation | tous, S1 | Qui utilise le système et pour quoi faire ? |
| 2 | `sysml-exigences.png` | SysML : diagramme d'exigences | tous, S1 | Que doit garantir le système, et qu'est-ce qui le prouve ? |
| 3 | `sysml-bdd.png` | SysML : diagramme de définition de blocs | tous, S1 | De quels blocs est fait le système ? |
| 4 | `uml-classes.png` | UML : diagramme de classes | US-03 | Quels modules et quelles données dans le code ? |
| 5 | `sysml-ibd.png` | SysML : diagramme de blocs internes | US-06 | Quelles informations circulent entre les blocs ? |
| 6 | `uml-sequence.png` | UML : diagramme de séquence | US-01, US-02 | Dans quel ordre les modules s'appellent-ils ? |
| 7 | `uml-activite.png` | UML : diagramme d'activité | US-05, US-11 | Quel est l'algorithme du programme, avec ses erreurs ? |
| 8 | `sysml-etats.png` | SysML (ou UML) : diagramme d'états | US-05 | Dans quels états passe le programme ? |
| 9 | `uml-deploiement-ci.png` | UML : diagramme de déploiement | tous, S1 | Où s'exécutent la compilation, les tests et la documentation ? |
| 10 | `etat-ligne-journal.png` | UML : diagramme d'états (machine à états) | US-01, US-02 | Quand une ligne est-elle valide, rejetée ou ignorée ? |
| 11 | `etat-user-story.png` | UML : diagramme d'états | US-06 | Quel est le cycle de vie d'une user story ? |
| 12 | `etat-pull-request.png` | UML : diagramme d'états | US-04, US-10 | Quel est le cycle de vie d'une pull request ? |
| 13 | `etat-fichier-git.png` | UML : diagramme d'états | US-04, US-10 | Dans quels états est un fichier Git, et quelle commande change d'état ? |
| 14 | `etat-execution-ci.png` | UML : diagramme d'états | US-10 | Pourquoi la CI passe-t-elle au vert ou au rouge ? |
| 15 | `etat-force-brute-ip.png` | UML : diagramme d'états | US-03 | Comment l'algorithme de force brute décide-t-il d'alerter ? |
| 16 | `uml-sequence-parallele.png` | UML : diagramme de séquence | US-13 | Que font les quatre threads et quand `main` les attend-il ? |
| 17 | `etat-thread.png` | UML : diagramme d'états | US-13 | Quand un thread est-il bloqué ? |
| 18 | `uml-sequence-serveur.png` | UML : diagramme de séquence | US-14 | Que se passe-t-il pour un client sur le serveur ? |
| 19 | `uml-deploiement-reseau.png` | UML : diagramme de déploiement | US-14 | Où est chaque élément du réseau ? |
| 20 | `etat-connexion-client.png` | UML : diagramme d'états | US-14 | Que devient une connexion sur le serveur ? |

Les chronologies `thread-data-race`, `thread-mutex`, `thread-semaphore` et le `gantt` sont **fournis** : on les lit et on les explique, on ne les redessine pas.

## 3. Contenu attendu, diagramme par diagramme

### 3.1 Cas d'utilisation
- **Acteurs** : *Analyste SOC* (humain), *Exploitant* (humain), *GitHub Actions* et *Machine cliente* (systèmes).
- **Cas** : *Analyser un fichier de logs*, *Lire et valider le journal*, *Détecter la force brute*, *Détecter une IP de la liste noire*, *Détecter une connexion hors horaires*, *Détecter un succès après des échecs*, *Produire le rapport*, *Enregistrer le rapport dans un fichier*, *Compiler et tester automatiquement*, *Recevoir des lignes par le réseau*, *Consulter les statistiques du serveur*.
- **Relations** : *Analyser…* **inclut** (`«include»`) la lecture et les quatre règles de détection ; *Enregistrer le rapport…* **étend** (`«extend»`) *Produire le rapport* (optionnel : seulement si un second argument est donné).
- **À comprendre** : `include` = toujours exécuté ; `extend` = parfois, sous condition.

### 3.2 Exigences (SysML)
- Une exigence racine `REQ-0` et 15 exigences `EX-01` à `EX-15` (voir `docs/01-cahier-des-charges.md`, § 6), avec leurs propriétés `id`, `text` et la liste des cas de recette qui les vérifient (`verifiedBy`).
- Relations `«deriveReqt»` de `REQ-0` vers chaque `EX-xx` ; relations `«satisfy»` des blocs vers les exigences qu'ils satisfont.
- **À comprendre** : une exigence sans test ni bloc n'est pas « traçable ». Le diagramme est la **carte de la traçabilité** : exigence → bloc → test.

### 3.3 Définition de blocs (SysML)
- Bloc `«system» CyberLog` avec ses **valeurs** (`seuilEchecs = 5`, `fenetre = 60 s`, `heureDebut = 7`, `heureFin = 20`).
- Blocs composants reliés par **composition** (losange plein) : `LecteurDeJournal`, `Detecteur`, `GenerateurDeRapport`, `Chronometre`. Blocs extérieurs : `FichierJournal`, `Rapport`.
- **À comprendre** : le BDD répond à « de quoi est-il fait ? », l'IBD à « comment communiquent-ils ? ».

### 3.4 Classes (UML)
- Structures `LogEntry` et `Alerte` avec leurs attributs ; classe `Chrono` ; modules `Journal`, `Detection`, `Rapport` (stéréotype `«module»` ou classe utilitaire) ; programme `cyberlog`.
- Relations de **dépendance** (flèche pointillée) : `cyberlog` utilise les modules ; `Journal` produit des `LogEntry` ; `Detection` lit des `LogEntry` et produit des `Alerte`.
- Visibilité : `+` public, `-` privé. Types écrits comme en C++.
- **À comprendre** : ici peu d'héritage, car le code est volontairement simple. *Extension pour les plus avancés* : transformer les règles de détection en classes dérivées d'une classe abstraite `Regle` et dessiner l'héritage.

### 3.5 Blocs internes (SysML)
- Parties : `lecteur`, `detecteur`, `generateur`, `chrono`, et les extérieurs `fichier` et `rapport`.
- **Flux d'information** (`«itemFlow»`) : lignes de texte → entrées → alertes → texte du rapport ; durée (ms) du chronomètre vers le générateur ; nombre de lignes rejetées du lecteur vers le générateur.

### 3.6 Séquence (UML)
- **Lignes de vie** : Analyste, cyberlog (main), Journal, Detection, Chrono, Rapport.
- **Messages** dans l'ordre : lancement → `lireFlux` (appels `lireLigne` répétés, message sur soi-même) → retour des entrées → création du chronomètre → `analyser` (détections et tri) → retour des alertes → `millisecondes()` → `ecrireRapport` → rapport.
- Messages synchrones = flèche pleine ; retours = flèche pointillée.

### 3.7 Activité (UML)
- Début, fin(s), actions, **décisions** (losanges) : « fichier donné ? », « ouverture réussie ? », « 2e argument donné ? ».
- Les quatre règles peuvent être dessinées **en parallèle** (barre de fork / join).
- **Deux fins d'erreur** (code retour 1) et une fin normale (code 0).

### 3.8 États
- États : `VérificationArguments`, `OuvertureFichier`, `LectureJournal`, `Analyse`, `EcritureRapport`, `Terminé`, `ErreurUsage`, `ErreurFichier`.
- Transitions avec **gardes** entre crochets : `[argc < 2]`, `[fichier non ouvert]`.

### 3.9 Déploiement
- Nœuds : poste de l'étudiant, GitHub (dépôt, issues/projets), runners `ubuntu-latest` et `windows-latest`, job de documentation (Doxygen).
- Artefacts : résultats du banc d'essai, `cyberlog.exe` de la Release.
- Liens : `push` → dépôt → déclenche les deux runners ; l'étiquette `v*` déclenche la Release.

## 4. Auto-contrôle avant de rendre un diagramme
- [ ] Le titre dit ce que montre le diagramme.
- [ ] Chaque nom existe dans le code ou dans `docs/02-analyse.md`.
- [ ] Aucune flèche sans signification (légende du type de relation).
- [ ] Un coéquipier a relu et sait expliquer le diagramme **sans** vous aider.
- [ ] Le PNG est dans `docs/diagrammes/` et référencé dans `docs/03-conception.md`.

## 5. Diagrammes d'états-transitions (UML)
Un diagramme d'états montre **les états** d'un objet (ou d'un processus) et **les transitions** qui le font passer d'un état à un autre. Dans Visual Paradigm : *Nouveau diagramme → Diagramme d'états* (State Machine Diagram).

**Éléments** : état initial (disque noir), états (rectangles aux coins arrondis), transitions (flèches), état final (disque noir cerclé), état composite (facultatif).
**Étiquette d'une transition** : `événement [garde] / action`
- *événement* : ce qui déclenche (`git commit`, `échec LOGIN`, `nouveau push`) ;
- *garde* : condition entre crochets, **vraie ou fausse** (`[ligne vide]`, `[CI verte]`) ;
- *action* : ce qui est exécuté pendant la transition, après la barre oblique (`/ rejetees++`).

**Règles de qualité** : un seul état initial ; depuis un même état, les gardes de deux transitions de même événement doivent s'exclure (sinon le diagramme est ambigu) ; chaque état doit pouvoir être quitté, sauf l'état final ; noms d'états au singulier, sans verbe d'action (« Rejetée », pas « Rejeter »).

| Diagramme | États à dessiner | À comprendre |
|---|---|---|
| `etat-ligne-journal` | Lue, Nettoyée, Découpée, Ignorée, Rejetée, Valide | le lien avec `lireLigne` : chaque garde est un `if` du code |
| `etat-user-story` | Backlog, Prête, Dans le sprint, En cours, En revue, Terminée | Definition of Ready (Backlog → Prête) et Definition of Done (En revue → Terminée) |
| `etat-pull-request` | Brouillon, Ouverte, CI rouge, En revue, Approuvée, Fusionnée, Fermée | pourquoi on ne fusionne pas une PR dont la CI est rouge |
| `etat-fichier-git` | Non suivi, Inchangé, Modifié, Indexé | `git add` et `git commit` sont deux transitions différentes |
| `etat-execution-ci` | En attente, Configuration, Compilation, Tests, Succès, Échec | un échec à n'importe quelle étape arrête tout |
| `etat-force-brute-ip` | Aucun échec récent, Comptage, Alerte émise, Fin du journal | la boucle sur soi-même `[compte < 4]` et l'état qui « oublie » après 60 s |
| `etat-thread` | Créé, En exécution, Bloqué, Terminé | `join()` ne change pas l'état du thread : il fait attendre **le thread appelant** |

**Lien avec SysML** : la machine d'états SysML (`sysml-etats.png`) a la même notation ; la différence est le contexte (un *bloc* du système au lieu d'une classe).
**Exercice de relecture** : pour `etat-force-brute-ip`, déroulez à la main le cas « échecs à 0, 15, 30, 45 puis 59 s » et le cas « …, 60 s » : dans quel état finit-on ?
