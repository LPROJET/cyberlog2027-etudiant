# CyberLog 2027 : mini-projet Cyber

Programme C++17 qui lit un **journal de connexions**, détecte les comportements dangereux (force brute, IP interdites, connexions hors horaires, compte compromis) et écrit un **rapport d'alertes**. Un serveur TCP reçoit aussi des lignes de journal.

Vous travaillez en **binôme**, sur **une story**, dans **un dépôt par groupe**. Votre enseignante est le Product Owner. Un binôme différent est Scrum Master à chaque séance.

## Pour commencer (en console)
```
git clone https://github.com/LPROJET/<nom-du-depot-de-votre-groupe>.git
cd <nom-du-depot-de-votre-groupe>
git switch -c feature/US-0X-nom-de-la-story
```
Puis dans Visual Studio 2022 : *Fichier → Ouvrir → Dossier…* et choisissez ce dossier. Visual Studio sert à **éditer, compiler et lancer les tests**. Tout le reste (git add, commit, push, pull request) se fait **en console**, dans le terminal de Visual Studio (*Affichage → Terminal*).

## Compiler et tester
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```
`tests_unitaires <texte>` lance seulement les tests dont le nom contient `<texte>`. Un test « en attente » (message `EN ATTENTE ... ce test est a completer`) est à écrire par vous. Le résumé final donne `N tests, M en echec, P en attente` : un test en attente ne fait pas échouer la CI, donc `main` est vert dès le départ.

## Où trouver quoi
| Dossier | Contenu |
|---|---|
| `docs/stories/` | **la fiche de votre story** : à lire en premier |
| `docs/` | cahier des charges, analyse, conception, diagrammes |
| `docs/guides/` | guides : Git, Visual Studio, Code::Blocks, tests, Doxygen, sockets, ThreadSanitizer… |
| `src/`, `app/` | le code ; une story = un fichier dans `src/` |
| `tests/` | les tests : lisez-les avant de coder |
| `.github/` | modèles d'issue et de pull request, intégration continue |

## Règles du jeu
- Une branche par story, une pull request par story, relue par le binôme suivant.
- Le projet compile **sans avertissement** et **tous les tests passent** avant la pull request.
- Chaque fonction que vous écrivez est commentée en **Doxygen** (`@brief`, `@param`, `@return`) : `docs/guides/guide-doxygen.md`.
- Les branches `fourni/` contiennent du code déjà écrit à **intégrer** : voir la fiche de la story.
