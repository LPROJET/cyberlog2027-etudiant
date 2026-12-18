# 04 - Backlog produit

14 stories : 10 obligatoires (**26 points**) et 4 bonus (**11 points**). « Fournie » : le code est donné, le binôme **intègre et explique**. « Codée » : le binôme écrit le code après avoir complété les tests « à trous » (un test « en attente » ne fait pas échouer la CI).

| ID | User story | Priorité | Pts | Sprint | Nature | Critères d'acceptation (extraits) |
|---|---|---|---|---|---|---|
| US-10 | En tant que **développeur**, je veux une CI qui compile et teste à chaque push, afin de ne jamais casser `main` | Must | 1 | 1 | fournie | PR : coches vertes (Linux, Windows) ; un test cassé donne une croix rouge |
| US-01 | En tant qu'**analyste SOC**, je veux charger un fichier de logs, afin de l'analyser | Must | 3 | 1 | codée | 10 lignes valides : 10 entrées ; flux vide : 0 |
| US-02 | ... je veux que les lignes invalides soient ignorées et comptées | Must | 2 | 1 | codée | 1 ligne corrompue sur 11 : 10 entrées, 1 rejet ; lignes vides non comptées ; `\r` accepté |
| US-03 | ... je veux être alerté d'une force brute (5 échecs / 60 s) | Must | 5 | 1 | codée | 5 échecs en 40 s : 1 alerte ; 4 échecs : aucune ; bornes 59 s / 60 s |
| US-04 | ... je veux être alerté d'une IP de la liste noire | Must | 2 | 1 | codée | IP vue 3 fois : 1 alerte ; liste vide : aucune |
| US-05 | ... je veux être alerté des connexions hors 7 h-20 h UTC | Should | 3 | 2 | codée | 03:00 : alerte ; 07:00 : non ; 19:59:59 : non ; 20:00 : oui |
| US-06 | ... je veux un rapport trié par gravité | Must | 3 | 2 | codée | CRITIQUE, ELEVEE, MOYENNE ; à niveau égal par date |
| US-11 | ... je veux être alerté d'une connexion réussie juste après des échecs | Should | 2 | 2 | fournie | succès < 60 s après la 5e échec : alerte CRITIQUE |
| US-13 | ... je veux observer threads, mutex et sémaphore | Could | 3 | 2 | fournie | `Parallele.*`, `Mutex.*`, `Semaphore.*` verts ; ThreadSanitizer sans alerte |
| US-14 | ... je veux recevoir des lignes par le réseau | Could | 2 | 2 | fournie | `rafale 4 20000` : `STATS requetes=80005` |
| US-07 | ... je veux enregistrer le rapport dans un fichier | Should | 1 | bonus | déjà faite (`main.cpp`) | 2e argument : fichier créé |
| US-08 | ... je veux connaître le temps d'analyse | Should | 2 | bonus | déjà faite (`chrono`) | ligne `Duree d'analyse` |
| US-09 | ... je veux analyser 100 000 lignes en moins de 2 s | Could | 5 | bonus | codée (rapide) | < 2000 ms en Release ; résultats identiques |
| US-12 | ... je veux régler seuil et fenêtre en ligne de commande | Could | 3 | bonus | codée (options) | `--seuil 3 --fenetre 30` |

**Sprint 1** : US-10, US-01, US-02, US-03, US-04 = **13 points**. **Sprint 2** : US-05, US-06, US-11, US-13, US-14 = **13 points**. Bonus : US-07, US-08, US-09, US-12 = **11 points** (US-07 et US-08 sont déjà livrées par `main.cpp` et `chrono`).

## Distribution par groupe
| | Groupe G14B (4 binômes) | Groupe G23B (3 binômes) |
|---|---|---|
| B1 | US-01 → US-06 | US-01 + US-02 → US-06 |
| B2 | US-02 → US-05 (tests en S1, code en S2) | US-03 → US-11 + US-13 |
| B3 | US-03 → US-11 | US-04 + US-10 → US-05 + US-14 |
| B4 | US-04 + US-10 → US-13 + US-14 | - |

La distribution se fait en S1 **selon le niveau** de chaque binôme (le plus à l'aise prend US-03).

## Pour chaque story, vérifiez
INVEST (Indépendante, Négociable, de Valeur, Estimable, Petite, Testable) ; critères en *Étant donné / Quand / Alors* ; issue, jalon de sprint et étiquette de priorité dans GitHub ; Definition of Done respectée.
