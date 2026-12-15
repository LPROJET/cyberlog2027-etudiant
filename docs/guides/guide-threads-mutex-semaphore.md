# Guide : threads, mutex et sémaphore dans CyberLog (US-13, séance S3 bis du 22/01)

Le code est **fourni** (branche `fourni/US-13-threads-mutex-semaphore`). Votre travail : **prédire, observer, expliquer**. Diagrammes de référence : `thread-data-race.png`, `thread-mutex.png`, `thread-semaphore.png`, `uml-sequence-parallele.png`, `etat-thread.png`.

## 1. Les idées
| Mot | Ce que c'est | Image |
|---|---|---|
| **Thread** | un fil d'exécution dans le programme | un cuisinier de plus |
| **`join()`** | attendre la fin d'un thread | attendre que le cuisinier ait fini |
| **Data race** | deux threads modifient la même donnée sans protection : résultat imprévisible | deux personnes qui écrivent sur la même ligne |
| **Mutex** | verrou : **un seul** thread à la fois dans la section critique | clé des toilettes |
| **Sémaphore** | compteur de places : **au plus N** threads à la fois | parking de N places |

## 2. Analyse en parallèle (`analyserEnParallele`)
Quatre threads, un par règle (force brute, liste noire, hors horaires, succès après échecs). Chacun écrit dans **son propre** vecteur : pas de data race. Après les `join()`, `main` fusionne et trie. Le résultat doit être **identique** à `analyser` (test `Parallele.*`).

**Question** : est-ce plus rapide ? Pas forcément : lancer un thread a un coût. Sur 100 000 lignes : environ 32 ms en séquentiel, 20 ms en parallèle. Mesurez chez vous : `cyberlog --parallele fichier.log`.

## 3. Fiche d'expérience 1 : le compteur
1. Lisez `src/compteur.h` : `CompteurProtege` (avec mutex) et `CompteurNonProtege` (sans).
2. **Prédisez** : 4 threads font 100 000 ajouts chacun. Que vaut le total sans protection ? Avec mutex ? (Écrivez votre prédiction.)
3. Lancez `demo_threads` (en Release **puis** en Debug). Le total avec mutex est toujours **400 000**. Sans protection, le résultat est **incertain** : il peut être juste « par chance » (en Release, le compilateur peut regrouper les additions), ce qui rend les data races **dangereuses** : aucune erreur visible.
4. **Expliquez** avec `thread-data-race.png` : deux threads lisent 5, calculent 6, écrivent 6 : un ajout est perdu.
5. La perte devient visible dans le serveur : voir `guide-serveur-tcp.md` (`serveur_sans_mutex`, environ 79 967 au lieu de 80 005).
6. ThreadSanitizer (section 5) détecte la data race **à coup sûr**, même quand le résultat est juste.
7. Test automatique : `Mutex.QuatreThreadsAjoutentEnMemeTemps` (4 threads × 50 000 ajouts = 200 000).

## 4. Fiche d'expérience 2 : le parking
1. Lisez `src/semaphore.h` : `acquerir()` attend une place, `liberer()` la rend.
2. **Prédisez** : 5 voitures, 2 places, 200 ms par voiture. Combien de temps au total ?
3. Lancez `demo_threads` : 3 vagues de 200 ms = environ 600 ms.
4. **Expliquez** avec `thread-semaphore.png`.

## 5. ThreadSanitizer
Sous Linux : `cmake -S . -B build-tsan -DCMAKE_CXX_FLAGS=-fsanitize=thread` puis compiler et lancer les tests de threads : aucun avertissement avec `CompteurProtege`. La CI a un job dédié. **Ne l'activez pas pour les mesures de performance.**

## 6. Mutex ou sémaphore ?
| Question | Réponse |
|---|---|
| Une seule voiture sur le pont à la fois | mutex |
| Au plus 4 clients servis à la fois | sémaphore |
| Protéger un compteur partagé | mutex |

## 7. Pièges
- Oublier `join()` : le programme se termine brutalement.
- Verrouiller sans libérer (utilisez `std::lock_guard`).
- Penser que « plus de threads = plus vite ».
