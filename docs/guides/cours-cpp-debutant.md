# Cours de C++ pour débutant, pas à pas (avec le projet CyberLog)

**Public** : étudiant·e qui n'a jamais (ou à peine) programmé en C++. **Durée de lecture** : environ 3 h, à répartir avant les séances S1, S3 et S3 bis. **But** : comprendre assez de C++ pour lire et compléter les `TODO` de CyberLog. Ce n'est pas un cours complet du langage : on n'étudie que ce qui sert au projet.

## Comment utiliser ce cours
- Chaque chapitre a trois parties : **la théorie** (l'idée en mots simples), **pas à pas** (un exemple détaillé ligne par ligne) et **à retenir**.
- Les exemples marqués *(programme complet)* se compilent seuls. Recopiez-les **à la main** (ne copiez-collez pas) : on apprend avec les doigts. Compilation : `g++ -std=c++17 -Wall -Wextra exemple.cpp -o exemple` puis `./exemple` (`exemple.exe` sous Windows), ou créez un projet dans Visual Studio.
- Un message du compilateur n'est pas une insulte : c'est une indication. Lisez **la première erreur seulement**, corrigez-la, recompilez.

| Chapitre | Sujet | Utile pour |
|---|---|---|
| 1 | Un programme, de la source à l'exécution | tout |
| 2 | Variables et types | `LogEntry`, `Alerte` |
| 3 | Afficher et lire (flux) | `ecrireRapport`, `lireFlux` |
| 4 | Conditions | `lireLigne`, règles de détection |
| 5 | Boucles | toutes les détections |
| 6 | Fonctions | tout le projet |
| 7 | Passage par valeur, par référence, `const` | signatures de `src/` |
| 8 | Texte : `std::string` | `lireLigne` |
| 9 | Tableaux dynamiques : `std::vector` | listes d'entrées et d'alertes |
| 10 | Structures (`struct`) | `LogEntry`, `Alerte` |
| 11 | Plusieurs fichiers : `.h` et `.cpp` | organisation de `src/` |
| 12 | Dictionnaires : `std::map` | force brute rapide |
| 13 | Tester son code | `tests/` |
| 14 | Vitesse d'un programme (complexité) | bonus (US-09) |
| 15 | Threads, mutex, sémaphore | séance S3 bis |
| 16 | Les classes : protéger un état | `CompteurProtege`, `Semaphore`, `Chrono` (lecture facultative) |
| 17 | Les erreurs fréquentes et comment les lire | tout |
| 18 | Exercices corrigés | révision |

---

# Chapitre 1. Un programme, de la source à l'exécution

## Théorie
Un ordinateur ne comprend pas le C++. Il comprend des instructions binaires (le *code machine*). Un programme appelé **compilateur** (`g++`, `cl` de Visual Studio…) traduit votre texte, le **code source**, en code machine.

La fabrication d'un programme se fait en **trois étapes** :
1. **Préprocesseur** : traite les lignes qui commencent par `#` (par exemple `#include <iostream>` : « recopie ici le contenu du fichier `iostream` »).
2. **Compilation** : chaque fichier `.cpp` est traduit séparément en un fichier objet (`.o` ou `.obj`). C'est là qu'apparaissent les **erreurs de syntaxe** (point-virgule oublié, nom inconnu).
3. **Édition de liens** (*link*) : le *linker* assemble les fichiers objets et les bibliothèques en un seul programme exécutable. C'est là qu'apparaissent les erreurs `undefined reference` (GCC) ou `LNK2019` (Visual Studio) : « vous avez promis une fonction mais personne ne l'a écrite ».

```
 monprog.cpp ──préprocesseur──► compilation ──► monprog.o ─┐
 autre.cpp   ──préprocesseur──► compilation ──► autre.o   ─┼─► édition de liens ──► monprog (exécutable)
                                                bibliothèques ─┘
```
**CMake** (utilisé dans CyberLog) ne compile rien lui-même : il lit `CMakeLists.txt` et fabrique les commandes de compilation adaptées à votre machine.

## Pas à pas : votre premier programme
*(programme complet)*
```cpp
// exemple-complet
#include <iostream>

int main() {
    std::cout << "Bonjour CyberLog" << std::endl;
    return 0;
}
```
Lecture ligne par ligne :
1. `#include <iostream>` : on demande au préprocesseur de recopier la description des outils d'affichage (`std::cout`).
2. `int main()` : **tout programme C++ commence ici**. `int` signifie que `main` renvoie un nombre entier au système.
3. `{` et `}` délimitent le **bloc** (le corps de la fonction).
4. `std::cout << "…"` : on envoie du texte vers l'écran. `std::` indique que `cout` vient de la bibliothèque standard. `<<` « pousse » les éléments vers le flux, de gauche à droite.
5. `std::endl` : saut de ligne.
6. `;` termine **chaque instruction**. C'est l'oubli le plus fréquent du débutant.
7. `return 0;` : « tout s'est bien passé ». Une valeur différente de 0 signale une erreur (CyberLog renvoie 1 si le fichier est introuvable).

## À retenir
- Source → (préprocesseur) → compilation → édition de liens → exécutable.
- Erreur de **compilation** = problème d'écriture ; erreur de **liens** = fonction manquante.
- `main` est le point d'entrée ; `return 0` = succès.

---

# Chapitre 2. Variables et types

## Théorie
Une **variable** est une boîte nommée qui contient une valeur. Chaque boîte a un **type** : il dit ce que l'on peut ranger dedans et combien de mémoire elle occupe.

| Type | Contient | Exemple | Dans CyberLog |
|---|---|---|---|
| `int` | entier (environ ±2 milliards) | `int seuil = 5;` | seuil de la force brute |
| `long long` | grand entier (64 bits) | `long long t = 1767254400;` | horodatage (les secondes depuis 1970 dépassent bientôt `int`) |
| `double` | nombre à virgule | `double ms = 12.5;` | durée d'analyse |
| `bool` | `true` ou `false` | `bool valide = true;` | résultat de `lireLigne` |
| `char` | un caractère | `char sep = ';';` | séparateur `;` |
| `std::string` | du texte | `std::string ip = "10.0.0.1";` | adresse IP |

Règles :
- **Déclarer** une variable : `type nom = valeur;`. Initialisez toujours : une variable non initialisée contient n'importe quoi.
- Les **guillemets doubles** `"…"` entourent un texte ; les **apostrophes** `'…'` un seul caractère. `"a"` et `'a'` sont différents.
- `const` rend la valeur **non modifiable** : `const int SEUIL = 5;`. Le compilateur refuse alors toute modification : c'est une protection.
- Attention à la division entière : `7 / 2` vaut `3` (pas 3,5) ; `7 % 2` vaut `1` (le reste). Dans CyberLog, `horodatage % 86400` donne les secondes écoulées depuis minuit UTC (86400 = 24 × 3600).

## Pas à pas : de l'horodatage à l'heure
*(programme complet)*
```cpp
// exemple-complet
#include <iostream>

int main() {
    long long horodatage = 1767254400;           // secondes depuis le 01/01/1970
    long long secondesDuJour = horodatage % 86400; // reste de la division par 86400
    int heure = static_cast<int>(secondesDuJour / 3600);

    std::cout << "heure UTC : " << heure << std::endl;
    return 0;
}
```
1. `horodatage % 86400` : on enlève tous les jours entiers ; il reste les secondes de la journée en cours.
2. `/ 3600` : division entière ; on obtient les heures complètes (les minutes sont ignorées).
3. `static_cast<int>(…)` : conversion explicite d'un `long long` vers un `int`. On sait que le résultat est entre 0 et 23, donc sans risque. Sans conversion, le compilateur avertit d'une perte possible.
4. Résultat : `heure UTC : 8`.

## À retenir
- Un type, un nom, une valeur initiale. `const` si la valeur ne change pas.
- `/` entre entiers = division entière ; `%` = reste.

---

# Chapitre 3. Afficher et lire : les flux

## Théorie
Un **flux** (*stream*) est un tuyau dans lequel circulent des caractères. Trois flux sont prêts à l'emploi :
- `std::cout` : sortie normale (l'écran) ;
- `std::cerr` : sortie des **erreurs** (l'écran aussi, mais séparée : on peut rediriger les erreurs sans mélanger avec les résultats) ;
- `std::cin` : entrée clavier.

On les relie aux fichiers avec `#include <fstream>` : `std::ifstream` (lire un fichier), `std::ofstream` (écrire un fichier). Ils partagent les mêmes opérations que `cin` et `cout`.

Deux types **génériques** sont très utiles :
- `std::istream&` : « n'importe quel flux d'entrée » (clavier, fichier, ou texte en mémoire) ;
- `std::ostream&` : « n'importe quel flux de sortie ».

C'est pourquoi `lireFlux(std::istream&, …)` marche avec un fichier **et** avec du texte écrit dans un test, et pourquoi `ecrireRapport(std::ostream&, …)` écrit à l'écran, dans un fichier, ou dans un test.

## Pas à pas : lire un fichier ligne par ligne
*(programme complet : créez d'abord un fichier `essai.txt` avec trois lignes)*
```cpp
// exemple-complet
#include <fstream>
#include <iostream>
#include <string>

int main() {
    std::ifstream fichier("essai.txt");        // 1. ouvrir
    if (!fichier) {                            // 2. vérifier l'ouverture
        std::cerr << "Erreur : impossible d'ouvrir essai.txt" << std::endl;
        return 1;
    }
    std::string ligne;
    int numero = 0;
    while (std::getline(fichier, ligne)) {     // 3. lire une ligne à la fois
        numero++;
        std::cout << numero << " : " << ligne << std::endl;
    }
    return 0;                                  // 4. le fichier se ferme tout seul
}
```
1. `std::ifstream fichier("essai.txt")` : ouvre le fichier (dans le dossier **courant** d'exécution, pas forcément celui du code).
2. `if (!fichier)` : le flux, utilisé comme une condition, est « faux » si l'ouverture a échoué. On affiche l'erreur sur `cerr` et on **quitte avec le code 1**, comme `cyberlog`.
3. `std::getline(fichier, ligne)` lit jusqu'au saut de ligne et range le texte dans `ligne` ; elle renvoie le flux, qui devient « faux » à la fin du fichier : la boucle s'arrête.
4. À la fin du bloc, le fichier est fermé automatiquement.

**Piège Windows** : les fichiers créés sous Windows se terminent par `\r\n` ; `getline` retire `\n` mais laisse `\r`. C'est pourquoi `lireFlux` doit enlever le `\r` final (US-02).

## Mettre en forme
`#include <iomanip>` donne `std::fixed << std::setprecision(1)` : affiche un `double` avec 1 chiffre après la virgule (`12.5`). Utilisé pour `Duree d'analyse : 12.5 ms`.

## À retenir
- `cout` pour les résultats, `cerr` pour les erreurs.
- `if (!fichier)` : toujours tester l'ouverture.
- `while (getline(flux, ligne))` : la boucle classique de lecture.
- `istream&` / `ostream&` : fonctions utilisables avec fichier, écran ou test.

---

# Chapitre 4. Les conditions

## Théorie
`if` exécute un bloc **seulement si** la condition est vraie.
```cpp
if (condition) {
    ...
} else if (autreCondition) {
    ...
} else {
    ...
}
```
Opérateurs de comparaison : `==` (égal), `!=` (différent), `<`, `<=`, `>`, `>=`. **Attention** : `=` affecte une valeur, `==` compare. `if (x = 5)` compile mais est presque toujours une erreur.
Opérateurs logiques : `&&` (et), `||` (ou), `!` (non).

## Pas à pas : la règle « hors horaires » (US-05)
Une connexion est suspecte si c'est un `LOGIN` réussi **et** que l'heure est avant 7 h **ou** à partir de 20 h.
```cpp
if (e.evenement == "LOGIN" && e.resultat == "SUCCESS") {
    int heure = heureUtc(e.horodatage);
    if (heure < 7 || heure >= 20) {
        // créer une alerte
    }
}
```
Vérifions les **bornes** à la main (c'est ce que font les tests) :
| Heure | `heure < 7` | `heure >= 20` | Alerte ? |
|---|---|---|---|
| 3 | vrai | faux | oui |
| 7 | faux | faux | non |
| 19 (19:59:59) | faux | faux | non |
| 20 | faux | vrai | oui |

Les erreurs classiques se cachent aux bornes : `<` ou `<=` ? Dessinez toujours une ligne du temps.

## À retenir
- `==` compare, `=` affecte. `&&` = et, `||` = ou.
- Testez les **bornes** : juste avant, pile, juste après.

---

# Chapitre 5. Les boucles

## Théorie
Une boucle répète un bloc.
- **`for`** quand on connaît le nombre de tours (parcourir un tableau) :
  ```cpp
  for (std::size_t i = 0; i < taille; i++) { ... }
  ```
  trois parties : initialisation (`i = 0`), condition de poursuite (`i < taille`), pas (`i++` = ajouter 1).
- **`while`** quand on répète tant qu'une condition reste vraie (lecture d'un fichier).
- `break` sort de la boucle ; `continue` passe au tour suivant.

`std::size_t` est le type des tailles et des indices : un entier **sans signe** (jamais négatif). Mélanger `int` et `size_t` provoque des avertissements : utilisez `size_t` pour les indices.

## Pas à pas : compter les échecs d'une IP (cœur de US-03)
```cpp
int compte = 0;
for (std::size_t j = 0; j < entrees.size(); j++) {
    const LogEntry& autre = entrees[j];
    if (estEchec(autre) && autre.ip == e.ip) {
        compte++;
    }
}
```
Déroulé avec 4 entrées : `[échec 10.0.0.1, succès 10.0.0.1, échec 10.0.0.2, échec 10.0.0.1]` et `e.ip = "10.0.0.1"`.
| j | `autre` | échec ? | même IP ? | `compte` après |
|---|---|---|---|---|
| 0 | échec 10.0.0.1 | oui | oui | 1 |
| 1 | succès 10.0.0.1 | non | – | 1 |
| 2 | échec 10.0.0.2 | oui | non | 1 |
| 3 | échec 10.0.0.1 | oui | oui | 2 |

Résultat : `compte = 2`. **Faire ce tableau à la main** est la meilleure façon de comprendre (et de déboguer) une boucle.

## À retenir
- `for` pour parcourir, `while` pour répéter tant que.
- Indices : `std::size_t`, de `0` à `taille - 1` (condition `i < taille`, jamais `<=`).
- Déroulez une boucle dans un tableau de valeurs.

---

# Chapitre 6. Les fonctions

## Théorie
Une **fonction** est un petit programme nommé, qui reçoit des **paramètres** et renvoie un **résultat**. On découpe pour : (1) donner un nom à une idée, (2) éviter de recopier, (3) **tester** chaque morceau seul.

```
type_retourné nomDeLaFonction(type1 param1, type2 param2) {
    ...
    return valeur;
}
```
- Une fonction qui ne renvoie rien a le type `void`.
- On doit **déclarer** une fonction avant de l'utiliser (§ chapitre 11 : c'est le rôle des fichiers `.h`).
- Une fonction doit faire **une seule chose** et tenir à l'écran (moins de 30 lignes).

## Pas à pas : `heureUtc`
*(programme complet)*
```cpp
// exemple-complet
#include <iostream>

int heureUtc(long long horodatage) {
    return static_cast<int>((horodatage % 86400) / 3600);
}

int main() {
    std::cout << heureUtc(1767225600) << std::endl;   // minuit : 0
    std::cout << heureUtc(1767254400) << std::endl;   // 8 h : 8
    return 0;
}
```
- `int` avant le nom : la fonction renvoie un entier.
- `(long long horodatage)` : elle reçoit un grand entier ; à l'intérieur, il porte le nom `horodatage`.
- Appel : `heureUtc(1767225600)` est **remplacé par la valeur renvoyée**. Les deux appels de `main` donnent `0` et `8`.

## À retenir
- Une fonction = un nom, des paramètres, un type de retour, un corps.
- `void` : rien à renvoyer. `return` termine immédiatement la fonction.

---

# Chapitre 7. Passage par valeur, par référence, `const`

C'est **le** chapitre à bien comprendre pour lire les signatures de CyberLog.

## Théorie
Quand on appelle une fonction, les paramètres peuvent être transmis de trois façons :

| Écriture | Nom | Ce qui se passe | Quand l'utiliser |
|---|---|---|---|
| `int x` | par valeur | la fonction reçoit une **copie** ; modifier `x` ne change pas l'original | petits types (`int`, `bool`, `double`, `char`) |
| `const std::string& s` | par référence constante | pas de copie ; la fonction **lit** l'original mais ne peut pas le modifier | gros objets (`string`, `vector`, `struct`) qu'on ne modifie pas |
| `int& rejetees` | par référence | pas de copie ; la fonction **modifie** l'original | résultats supplémentaires, paramètres de sortie |

Le `&` signifie « un autre nom pour la même variable ».

## Pas à pas : trois fonctions, trois comportements
*(programme complet)*
```cpp
// exemple-complet
#include <iostream>
#include <string>

void parValeur(int n) { n = 100; }                    // modifie la COPIE (le compilateur avertit : normal ici)
void parReference(int& n) { n = 100; }                // modifie l'ORIGINAL
int longueur(const std::string& s) { return static_cast<int>(s.size()); }  // lit sans copier

int main() {
    int a = 1, b = 1;
    parValeur(a);
    parReference(b);
    std::cout << a << " " << b << std::endl;           // affiche : 1 100
    std::cout << longueur("10.0.0.1") << std::endl;    // affiche : 8
    return 0;
}
```
- Après `parValeur(a)`, `a` vaut toujours 1 : seule la copie a changé.
- Après `parReference(b)`, `b` vaut 100.
- `const std::string&` : on évite de copier un long texte à chaque appel, et le `const` garantit qu'on ne le modifie pas par accident.

## Dans CyberLog
```cpp
bool lireLigne(const std::string& ligne, LogEntry& entree);
```
- `ligne` : lue seulement (référence constante).
- `entree` : **remplie** par la fonction (référence modifiable : c'est une sortie).
- Le `bool` renvoyé dit si la ligne était valide.

```cpp
std::vector<LogEntry> lireFlux(std::istream& flux, int& rejetees);
```
La fonction a **deux résultats** : le vecteur (valeur de retour) et le nombre de lignes rejetées (écrit dans `rejetees`, passé par référence).

## À retenir
- Petit type : par valeur. Gros objet lu seulement : `const T&`. Résultat à rapporter : `T&`.
- Lisez `const X&` comme « je regarde X sans le toucher ».

---

# Chapitre 8. Le texte : `std::string`

## Théorie
`#include <string>`. Un `std::string` est un texte de longueur variable. Opérations utiles :

| Besoin | Écriture | Exemple |
|---|---|---|
| Longueur | `s.size()` | `"abc".size()` → 3 |
| Texte vide ? | `s.empty()` | |
| Concaténer | `a + b` | `"IP : " + ip` |
| Comparer | `==`, `!=` | `e.evenement == "LOGIN"` |
| Dernier caractère | `s.back()` | |
| Retirer le dernier | `s.pop_back()` | |
| Nombre → texte | `std::to_string(12)` | `"12"` |
| Texte → entier | `std::stoll("123")` | `123` (`long long`) |

**Concaténer un nombre** : `"Il y a " + 5` est une **erreur** ; écrivez `"Il y a " + std::to_string(5)`. Et `"a" + "b"` (deux textes littéraux) est une erreur : un des deux doit être un `std::string`.

## Pas à pas : découper une ligne de journal
Ligne : `1767254400;10.0.0.5;bob;LOGIN;SUCCESS`
CyberLog fournit `decouper(texte, ';')` qui renvoie un `std::vector<std::string>` : `{"1767254400", "10.0.0.5", "bob", "LOGIN", "SUCCESS"}`.

Voici l'algorithme de `lireLigne`, **en français d'abord** :
1. Copier la ligne ; si le dernier caractère est `\r`, le retirer.
2. Découper en champs avec `;`. S'il n'y a pas exactement 5 champs : **invalide**.
3. Le champ 0 doit être un nombre (`estNombre`) ; les champs 1 et 2 ne doivent pas être vides.
4. Le champ 3 doit être `LOGIN`, `LOGOUT`, `FILE_ACCESS` ou `SUDO` ; le champ 4 `SUCCESS` ou `FAIL`.
5. Sinon remplir `entree` (en convertissant le champ 0 avec `std::stoll`) et renvoyer `true`.

Puis en **C++** (une ébauche de la partie 1 et 2) :
```cpp
bool lireLigne(const std::string& ligne, LogEntry& entree) {
    std::string texte = ligne;                       // copie modifiable
    if (!texte.empty() && texte.back() == '\r') {    // fin de ligne Windows ?
        texte.pop_back();
    }
    std::vector<std::string> champs = decouper(texte, ';');
    if (champs.size() != 5) {
        return false;                                // pas 5 champs : rejetée
    }
    // ... étapes 3, 4 et 5 : à vous (TODO)
    (void)entree;
    return false;
}
```
Remarquez : on teste `!texte.empty()` **avant** `texte.back()` : appeler `back()` sur un texte vide est une erreur grave. L'ordre des conditions avec `&&` compte : si la première est fausse, la seconde n'est pas évaluée.

**Déroulé sur 3 lignes**
| Ligne | Résultat | Raison |
|---|---|---|
| `1767254400;10.0.0.5;bob;LOGIN;SUCCESS` | valide | 5 champs corrects |
| `1767254400;10.0.0.5;bob;LOGIN` | rejetée | 4 champs |
| `12abc;10.0.0.5;bob;LOGIN;SUCCESS` | rejetée | `12abc` n'est pas un nombre |

## À retenir
- `string` : `size`, `empty`, `back`, `+`, `==`.
- `to_string` (nombre → texte), `stoll` (texte → nombre, après avoir vérifié avec `estNombre`).
- Vérifiez qu'un texte n'est pas vide avant d'accéder à un caractère.

---

# Chapitre 9. Tableaux dynamiques : `std::vector`

## Théorie
`#include <vector>`. Un `std::vector<T>` est une liste de valeurs de type `T`, dont la taille **s'adapte**. Pas besoin de gérer la mémoire soi-même.

| Besoin | Écriture |
|---|---|
| Créer un vecteur vide | `std::vector<int> v;` |
| Ajouter à la fin | `v.push_back(42);` |
| Nombre d'éléments | `v.size()` |
| Accéder (indices de 0 à size-1) | `v[0]`, `v[i]` |
| Vide ? | `v.empty()` |
| Ajouter un autre vecteur | `v.insert(v.end(), w.begin(), w.end());` |
| Trier | `std::sort(v.begin(), v.end());` (`#include <algorithm>`) |

Le premier élément est `v[0]`, le dernier `v[v.size() - 1]`. `v[5]` sur un vecteur de 3 éléments n'est **pas** signalé : comportement indéfini (plantage possible). C'est pourquoi les tests de CyberLog utilisent `ASSERT_EQ(3, taille)` **avant** d'écrire `alertes[0]`.

## Pas à pas : la liste des IP déjà signalées
*(programme complet)*
```cpp
// exemple-complet
#include <iostream>
#include <string>
#include <vector>

bool contient(const std::vector<std::string>& liste, const std::string& valeur) {
    for (std::size_t i = 0; i < liste.size(); i++) {
        if (liste[i] == valeur) return true;
    }
    return false;
}

int main() {
    std::vector<std::string> signalees;
    signalees.push_back("10.0.0.1");
    signalees.push_back("10.0.0.2");

    std::cout << contient(signalees, "10.0.0.2") << std::endl;   // 1 (vrai)
    std::cout << contient(signalees, "10.0.0.9") << std::endl;   // 0 (faux)
    return 0;
}
```
`contient` parcourt la liste ; dès qu'elle trouve la valeur, elle renvoie `true` ; sinon, après la boucle, `false`. C'est exactement l'outil fourni dans `detection.h`, et il sert à n'émettre **qu'une alerte par IP**.

## À retenir
- `push_back` ajoute, `size()` compte, `v[i]` lit (de 0 à `size()-1`).
- Ne jamais lire `v[i]` sans être sûr que `i < v.size()`.

---

# Chapitre 10. Les structures (`struct`)

## Théorie
Une **structure** regroupe plusieurs variables (des **champs**) sous un seul nom : un nouveau type que vous définissez.
```cpp
struct LogEntry {
    long long horodatage = 0;
    std::string ip;
    std::string utilisateur;
    std::string evenement;
    std::string resultat;
};
```
On accède aux champs avec un point : `e.ip`, `e.horodatage`. `LogEntry` est un **modèle** ; `LogEntry e;` crée **un exemplaire** (un objet).

## Pas à pas
*(programme complet)*
```cpp
// exemple-complet
#include <iostream>
#include <string>
#include <vector>

struct Alerte {
    int niveau;
    std::string ip;
};

int main() {
    Alerte a;               // un exemplaire
    a.niveau = 3;
    a.ip = "203.0.113.66";

    std::vector<Alerte> alertes;   // un vecteur d'Alerte
    alertes.push_back(a);

    for (std::size_t i = 0; i < alertes.size(); i++) {
        std::cout << "niveau " << alertes[i].niveau << " depuis " << alertes[i].ip << std::endl;
    }
    return 0;
}
```
1. On définit le type `Alerte` (niveau et IP).
2. On crée `a` et on remplit ses champs.
3. `push_back(a)` ajoute **une copie** de `a` au vecteur.
4. `alertes[i].niveau` : l'élément `i`, puis son champ `niveau`.

## À retenir
- `struct` = regrouper des données liées. Accès par `.champ`.
- `std::vector<Alerte>` : une liste de structures : le modèle de données de CyberLog.

---

# Chapitre 11. Plusieurs fichiers : `.h` et `.cpp`

## Théorie
Un projet ne tient pas dans un seul fichier. On sépare :
- le **fichier d'en-tête** `.h` : la **déclaration** (le « mode d'emploi » : noms, types des paramètres), sans le code ;
- le **fichier source** `.cpp` : la **définition** (le code).

Exemple avec `journal.h` / `journal.cpp` :
```cpp
// journal.h : « cette fonction existe »
#pragma once
bool lireLigne(const std::string& ligne, LogEntry& entree);

// journal.cpp : « voici comment elle fonctionne »
#include "journal.h"
bool lireLigne(const std::string& ligne, LogEntry& entree) { ... }
```
- `#pragma once` : empêche d'inclure le même `.h` deux fois (sinon : erreurs de « redéfinition »).
- `#include <vector>` (chevrons) : fichier de la bibliothèque standard. `#include "journal.h"` (guillemets) : **votre** fichier.
- Les fichiers `.cpp` d'un projet sont compilés séparément, puis assemblés par l'édition de liens.

Pourquoi séparer ? Le fichier de tests peut inclure `journal.h` pour **utiliser** `lireLigne` sans avoir besoin de son code ; on peut modifier `journal.cpp` sans recompiler tout le projet.

## Pas à pas : lire l'erreur `LNK2019` / `undefined reference`
Vous avez déclaré `lireLigne` dans `journal.h`, un test l'appelle, mais **personne n'a défini** la fonction (ou le fichier `.cpp` n'est pas dans `CMakeLists.txt`).
- La compilation du test réussit (la déclaration suffit).
- L'édition de liens échoue : `undefined reference to 'lireLigne(...)'`.
Remèdes : (1) écrire la fonction ; (2) vérifier que la signature du `.cpp` est **identique** à celle du `.h` (un `const` ou un `&` oublié crée une autre fonction !) ; (3) vérifier `CMakeLists.txt`.

## Les fonctions `inline` du projet
Dans `journal.h`, `decouper` et `estNombre` sont écrites **entièrement** dans le `.h` avec le mot `inline` : c'est autorisé pour de petites fonctions et ça évite de les mettre dans un `.cpp`. Vous n'avez pas à les modifier.

## À retenir
- `.h` = déclarations, `.cpp` = définitions. `#pragma once` en tête de chaque `.h`.
- Signature identique dans le `.h` et le `.cpp`.

---

# Chapitre 12. Les dictionnaires : `std::map`

## Théorie
`#include <map>`. Un `std::map<K, V>` associe à chaque **clé** de type `K` une **valeur** de type `V`, triées par clé. Pensez à un annuaire : le nom (clé) → le numéro (valeur).

| Besoin | Écriture |
|---|---|
| Créer | `std::map<std::string, int> compte;` |
| Écrire / modifier | `compte["10.0.0.1"] = 3;` |
| Compter | `compte["10.0.0.1"]++;` (la clé est créée à 0 si elle n'existe pas) |
| Parcourir | `for (auto it = compte.begin(); it != compte.end(); ++it)` ; `it->first` (clé), `it->second` (valeur) |

## Pas à pas : regrouper les échecs par IP (US-09)
*(programme complet)*
```cpp
// exemple-complet
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    // chaque IP -> la liste de ses horodatages d'échec
    std::map<std::string, std::vector<long long> > echecsParIp;
    echecsParIp["10.0.0.1"].push_back(100);
    echecsParIp["10.0.0.2"].push_back(105);
    echecsParIp["10.0.0.1"].push_back(110);

    for (std::map<std::string, std::vector<long long> >::iterator it = echecsParIp.begin();
         it != echecsParIp.end(); ++it) {
        std::cout << it->first << " : " << it->second.size() << " echec(s)" << std::endl;
    }
    return 0;
}
```
Affiche `10.0.0.1 : 2 echec(s)` puis `10.0.0.2 : 1 echec(s)`.
- `echecsParIp["10.0.0.1"]` renvoie (en la créant au besoin) la liste de cette IP : on peut y faire `push_back`.
- `it->first` / `it->second` : la clé et la valeur de l'élément courant.
- Intérêt : au lieu de relire **tout** le journal pour chaque échec (version simple), on regroupe **une fois**, puis on étudie chaque IP séparément : c'est la version rapide.

## À retenir
- `map` : clé → valeur. `m[clé]` lit ou crée.
- Regrouper avant de calculer évite de parcourir plusieurs fois les mêmes données.

---

# Chapitre 13. Tester son code

## Théorie
Un **test automatique** est un petit programme qui appelle votre fonction avec des données choisies et **compare** le résultat à ce qui est attendu. On le relance en un clic après chaque modification : on détecte tout de suite qu'on a cassé quelque chose.

Dans CyberLog (`tests/mini_test.h`, mêmes macros que GoogleTest) :
```cpp
TEST(Journal, LigneValide) {
    LogEntry e;
    bool ok = lireLigne("1767254400;10.0.0.5;bob;LOGIN;SUCCESS", e);
    EXPECT_TRUE(ok);
    EXPECT_EQ("bob", e.utilisateur);
}
```
- `TEST(Suite, Nom)` : déclare un test.
- `EXPECT_TRUE(condition)` : la condition doit être vraie.
- `EXPECT_EQ(attendu, obtenu)` : les deux valeurs doivent être égales ; sinon le message dit `obtenu vaut … au lieu de …`.
- `ASSERT_EQ` : comme `EXPECT_EQ` mais **arrête** le test (à utiliser avant `alertes[0]`).

## La méthode : rouge, vert, nettoyer
1. **Rouge** : on lit le test ; il échoue (la fonction n'existe pas encore). Ce n'est pas une erreur, c'est le point de départ. Dans CyberLog, un test écrit dont le code manque est d'abord « en attente » : on **supprime** sa ligne `EN_ATTENTE(...)` pour le rendre rouge.
2. **Vert** : on écrit le **minimum** de code pour qu'il passe.
3. **Nettoyer** : on rend le code lisible sans changer son comportement ; les tests assurent qu'on ne casse rien.
C'est la méthode des branches de story de CyberLog.

## Pas à pas : lire un test qui échoue
Vous voyez :
```
[ RUN  ] Journal.TropPeuDeChamps
    ECHEC tests/test_journal.cpp:19 : attendu faux : lireLigne("1767225600;192.168.1.10;alice", e)
[ECHEC ] Journal.TropPeuDeChamps
```
1. Le nom du test dit le **scénario** : une ligne avec trop peu de champs (ici 3 au lieu de 5).
2. La ligne `:19` du fichier de test dit **quelle vérification** a échoué.
3. « attendu faux : … » : le test attendait que `lireLigne` réponde `false`, et elle a répondu `true`.
4. Conclusion : votre fonction accepte à tort une ligne de 3 champs. Cherchez la vérification `champs.size() != 5`.

Bons tests : un cas normal, des cas **limites** (vide, une valeur juste avant/après la borne), un cas d'erreur.

## À retenir
- Un test = des données + un résultat attendu + une comparaison.
- Un test rouge **bien lu** vous dit où chercher.
- Ajoutez un test à chaque bug trouvé.

---

# Chapitre 14. La vitesse d'un programme : la complexité

## Théorie
Combien de temps prend un programme quand les données **doublent** ? On compte les opérations en fonction de **n** (le nombre de lignes).

| Forme | Notation | Si n double, le temps... | Exemple |
|---|---|---|---|
| une boucle | O(n) | double | compter les lignes |
| deux boucles imbriquées | O(n²) | **quadruple** | version simple de la force brute |
| tri | O(n log n) | un peu plus que double | `std::sort` |
| accès à une `map` | O(log n) | presque inchangé | chercher une IP |

La version **simple** de la force brute : pour chaque échec (n), on relit tout le journal (n) : n × n = n² opérations. Mesures réelles (Release) :

| Lignes | Simple (ms) | Rapide (ms) |
|---|---|---|
| 5 008 | 4,5 | 0,16 |
| 10 016 | 38,9 | 0,32 |
| 20 032 | 306,8 | 0,76 |
| 40 064 | 1 652,6 | 1,15 |
| 80 128 | 6 526,6 | 2,36 |

Chaque doublement multiplie le temps de la version simple par environ 4 à 9 (8,6 ; 7,9 ; 5,4 ; 3,9 ici : le facteur se rapproche de 4, comme prévu pour un coût quadratique) ; celui de la version rapide par environ 2. Les chiffres dépendent de la machine ; **la forme** de la courbe, non.

**Règles de mesure** : toujours en mode **Release** (Debug est bien plus lent) ; 3 mesures, on garde la médiane ; **avant** d'optimiser, un test prouve que le résultat reste identique.

## À retenir
- Boucle dans une boucle = n² : dangereux sur de grosses données.
- Regrouper (`map`) et trier transforme un n² en n log n.
- Mesurer avant et après ; ne jamais optimiser sans test.

---

# Chapitre 15. Threads, mutex, sémaphore

Lisez ce chapitre avant la séance S3 bis (22/01) ; le détail est dans `guide-threads-mutex-semaphore.md`.

## Théorie
- Un **thread** est un fil d'exécution. Un programme normal en a un seul ; avec `std::thread`, on en lance plusieurs qui avancent **en même temps** (sur plusieurs cœurs).
- Quand **deux threads écrivent** la même variable, il y a une **data race** : le résultat est imprévisible. `total++` = lire, ajouter 1, réécrire : deux threads peuvent lire la même valeur et **perdre** un ajout.
- Un **mutex** est une clé unique : seul le thread qui la possède entre dans la zone protégée.
- Un **sémaphore** est un panier de N jetons : N threads au plus entrent en même temps.

## Pas à pas : lancer deux threads
*(programme complet ; sous GCC ajoutez `-pthread`)*
```cpp
// exemple-complet
#include <iostream>
#include <mutex>
#include <thread>

int main() {
    int total = 0;
    std::mutex verrou;

    auto ajouter = [&] {                                   // une fonction anonyme (lambda)
        for (int i = 0; i < 100000; i++) {
            std::lock_guard<std::mutex> garde(verrou);     // verrouille...
            total++;                                       // ...zone protégée...
        }                                                  // ...déverrouille à la fin de chaque tour
    };

    std::thread t1(ajouter);
    std::thread t2(ajouter);
    t1.join();                                             // attendre la fin de t1
    t2.join();
    std::cout << total << std::endl;                       // toujours 200000
    return 0;
}
```
1. `[&] { ... }` : une **lambda** : une petite fonction sans nom ; `[&]` lui permet d'utiliser `total` et `verrou` par référence.
2. `std::thread t1(ajouter)` démarre tout de suite un fil qui exécute `ajouter`.
3. `lock_guard` verrouille le mutex à sa création et le libère automatiquement à sa destruction (fin du tour de boucle).
4. `join()` fait **attendre** le thread principal : sans `join`, le programme plante.
5. Retirez la ligne `lock_guard` : le résultat sera parfois juste, parfois faux. **Un résultat juste ne prouve rien** : ThreadSanitizer (`-fsanitize=thread`) détecte la data race à coup sûr.

## À retenir
- `join()` toujours. Un thread qui écrit dans **son propre** vecteur n'a pas besoin de mutex.
- Donnée partagée écrite = mutex. Ressource limitée à N = sémaphore.

---

# Chapitre 16. Les classes : protéger un état

*Chapitre facultatif : à lire pour comprendre `CompteurProtege`, `Semaphore` et `Chrono` (séance S3 bis).*

## Théorie
Une **structure** (chapitre 10) regroupe des données que tout le monde peut lire et modifier. Une **classe** regroupe des données **et** les fonctions qui les manipulent, en cachant les données :
- `private` : visible **seulement** à l'intérieur de la classe ;
- `public` : l'« interface », ce que les autres ont le droit d'appeler.

Les fonctions d'une classe s'appellent des **méthodes**. Les données cachées s'appellent des **attributs** ; dans CyberLog, leur nom se termine par `_` (`total_`, `places_`) pour ne pas les confondre avec les variables locales.

Pourquoi cacher ? Pour que **personne ne puisse mettre l'objet dans un état incohérent**. Dans CyberLog, on n'a pas de classe pour `LogEntry` ou `Alerte` (de simples données qui circulent) : on utilise une classe seulement quand il y a un **état à protéger** : un total partagé entre threads (`CompteurProtege`), un nombre de places (`Semaphore`), un instant de départ (`Chrono`).

## Pas à pas : un compteur
*(programme complet)*
```cpp
// exemple-complet
#include <iostream>

class Compteur {
public:
    void ajouter(int n) { total_ += n; }
    int valeur() const { return total_; }
private:
    int total_ = 0;
};

int main() {
    Compteur c;
    c.ajouter(3);
    c.ajouter(4);
    std::cout << c.valeur() << std::endl;   // affiche 7
    // c.total_ = 100;                      // ERREUR de compilation : total_ est privé
    return 0;
}
```
1. `class Compteur { ... };` : on définit un nouveau type. N'oubliez pas le `;` final.
2. `ajouter` et `valeur` sont **publiques** : c'est la seule porte d'accès.
3. `total_` est **privé** : `c.total_ = 100;` ne compile pas. Le compteur ne peut donc varier que par `ajouter`.
4. `const` après `valeur()` : « cette méthode **ne modifie pas** l'objet ». On peut alors l'appeler même sur un objet constant.
5. `int total_ = 0;` : valeur initiale, comme pour une variable.

## Constructeur
Un **constructeur** est une méthode spéciale, sans type de retour, qui s'exécute à la création de l'objet. Dans `semaphore.h` :
```cpp
explicit Semaphore(int places) : places_(places) {}
```
- `Semaphore s(2);` crée un sémaphore à 2 places : `places_` reçoit 2 (la partie après `:` est la **liste d'initialisation**).
- `explicit` interdit de convertir un simple `int` en `Semaphore` sans le vouloir.
- `Chrono` fait la même chose sans paramètre : son constructeur note l'heure de départ.

## Dans CyberLog
| Classe | Ce qu'elle cache | Ce qu'elle permet |
|---|---|---|
| `CompteurProtege` | `total_` et le mutex `verrou_` | `ajouter(n)`, `valeur()` : le mutex est pris à chaque appel |
| `CompteurNonProtege` | `total_` seul | les mêmes méthodes, sans protection (pour **voir** la data race) |
| `Semaphore` | `places_`, un mutex et une condition | `acquerir()`, `liberer()` |
| `Chrono` | `debut_` | `millisecondes()` |

Le `mutable` de `mutable std::mutex verrou_;` autorise à verrouiller le mutex même dans une méthode `const` comme `valeur()` : verrouiller ne change pas la valeur **visible** du compteur.

## Pour aller plus loin (hors programme du projet)
Une classe peut **hériter** d'une autre : une classe fille reprend ce que fait la classe mère et le précise. Avec des méthodes `virtual`, on appelle la même méthode sur des objets de classes différentes et chacun réagit à sa façon (le **polymorphisme**). CyberLog n'en utilise pas : ses quatre règles de détection sont quatre fonctions. Le dossier de conception (paragraphe « Choix de conception ») montre à quoi ressemblerait une hiérarchie de règles.

## À retenir
- `struct` : des données ouvertes. `class` : des données **privées** et des méthodes **publiques**.
- On crée une classe pour **protéger un état**, pas pour tout.
- `const` après une méthode : elle ne modifie pas l'objet.
- Le constructeur initialise l'objet.

---

# Chapitre 17. Les erreurs fréquentes et comment les lire

| Message (GCC / Visual Studio) | Sens | Remède |
|---|---|---|
| `expected ';' before ...` / `C2143` | point-virgule oublié **à la ligne précédente** | regarder la ligne **avant** celle indiquée |
| `'vector' is not a member of 'std'` / `C2039` | `#include <vector>` oublié | ajouter l'include |
| `'x' was not declared in this scope` / `C2065` | nom inconnu : faute de frappe, ou variable déclarée dans un autre bloc | corriger l'orthographe (majuscules !) |
| `no match for 'operator+'` | on additionne un texte et un nombre | `std::to_string(n)` |
| `invalid conversion from 'const char*'...` | mélange texte littéral / `std::string` / `char` | `"a"` ≠ `'a'` |
| `undefined reference to ...` / `LNK2019` | fonction déclarée mais non définie | écrire la fonction ; même signature ; fichier dans CMake |
| `multiple definition` / `LNK2005` | fonction définie dans un `.h` sans `inline`, ou `.cpp` inclus | fonctions dans les `.cpp` |
| `warning: unused parameter` | paramètre inutilisé (normal dans un squelette) | `(void)param;` ou l'utiliser |
| `warning: comparison of integer expressions of different signedness` | `int` comparé à `size_t` | utiliser `std::size_t` pour les indices |
| Le programme plante, sans message | accès hors limites (`v[10]` sur 3 éléments), texte vide, ou `thread` sans `join` | débogueur, `ASSERT_EQ` sur la taille |

## Méthode en 5 gestes
1. Lire **le premier** message seulement (les autres en découlent souvent).
2. Noter le fichier et la **ligne** ; regarder aussi la ligne précédente.
3. Corriger **une seule** chose, recompiler.
4. Si un test échoue : lire son nom, la ligne, « vaut … au lieu de … ».
5. Toujours bloqué ? Écrire sur papier les valeurs des variables à chaque tour de boucle (chapitre 5), ou utiliser le **débogueur** (point d'arrêt, exécution pas à pas, fenêtre *Variables locales* dans Visual Studio : `F9` point d'arrêt, `F5` lancer, `F10` ligne suivante, `F11` entrer dans la fonction).

---

# Chapitre 18. Exercices corrigés

Faites-les **sans regarder** la correction, puis comparez.

### Exercice 1 (chapitres 2 et 4)
Écrivez une fonction `std::string nomNiveau(int niveau)` qui renvoie `"CRITIQUE"` pour 3, `"ELEVEE"` pour 2 et `"MOYENNE"` pour toute autre valeur.

### Exercice 2 (chapitres 5 et 9)
Écrivez `int compterEchecs(const std::vector<bool>& resultats)` qui compte le nombre de `false` d'un vecteur de booléens.

### Exercice 3 (chapitres 7 et 8)
Écrivez `bool estNombre(const std::string& texte)` : vrai si le texte n'est pas vide et ne contient que des chiffres `0` à `9`.

### Exercice 4 (chapitres 9 et 10)
Avec la structure `Alerte { int niveau; std::string ip; }`, écrivez `int nombreCritiques(const std::vector<Alerte>& alertes)` qui compte les alertes de niveau 3.

### Exercice 5 (chapitres 5 et 14) : la fenêtre
Les horodatages (triés) d'une IP : `{0, 15, 30, 45, 59}`. Y a-t-il 5 échecs dans une fenêtre de 60 s ? Et pour `{0, 15, 30, 45, 60}` ? Justifiez avec la règle `heures[debut + 4] - heures[debut] < 60`.

### Exercice 6 (chapitre 13)
Écrivez trois tests `EXPECT_EQ` pour `nomNiveau` (un par niveau), puis un quatrième pour une valeur inattendue (par exemple 0).

### Exercice 7 (chapitre 16) : une classe qui protège un état
Écrivez une classe `RegistreEchecs` avec une méthode `enregistrer(const std::string& ip)` (un échec de plus pour cette IP) et une méthode `int nombre(const std::string& ip) const` (0 si l'IP est inconnue). Les échecs sont stockés dans un `std::map<std::string, int>` **privé**. Dans `main`, enregistrez deux échecs pour `10.0.0.1`, un pour `10.0.0.2`, puis affichez `nombre` pour ces deux IP et pour `10.0.0.9`.

### Exercice 8 (chapitre 16) : un constructeur
Écrivez une classe `Seuil` dont le constructeur `explicit Seuil(int maximum)` mémorise le maximum dans un attribut privé, et une méthode `bool depasse(int valeur) const` qui renvoie vrai si `valeur` est **strictement** supérieure au maximum. Que se passe-t-il si vous écrivez `Seuil t = 3;` ? Pourquoi ?

---

## Corrigés

**Exercice 1**
```cpp
std::string nomNiveau(int niveau) {
    if (niveau == 3) return "CRITIQUE";
    if (niveau == 2) return "ELEVEE";
    return "MOYENNE";
}
```
Chaque `return` termine la fonction : pas besoin de `else`.

**Exercice 2**
```cpp
int compterEchecs(const std::vector<bool>& resultats) {
    int compte = 0;
    for (std::size_t i = 0; i < resultats.size(); i++) {
        if (!resultats[i]) compte++;
    }
    return compte;
}
```

**Exercice 3**
```cpp
bool estNombre(const std::string& texte) {
    if (texte.empty()) return false;
    for (std::size_t i = 0; i < texte.size(); i++) {
        if (texte[i] < '0' || texte[i] > '9') return false;
    }
    return true;
}
```
On renvoie `false` dès qu'un caractère n'est pas un chiffre ; `true` seulement si la boucle a tout vérifié. Version testée : `"123"` → vrai ; `"12a"`, `""` → faux.

**Exercice 4**
```cpp
int nombreCritiques(const std::vector<Alerte>& alertes) {
    int compte = 0;
    for (std::size_t i = 0; i < alertes.size(); i++) {
        if (alertes[i].niveau == 3) compte++;
    }
    return compte;
}
```

**Exercice 5**
- `{0, 15, 30, 45, 59}` : `heures[4] - heures[0] = 59 - 0 = 59`, et `59 < 60` : **vrai**, donc 5 échecs dans la fenêtre : alerte.
- `{0, 15, 30, 45, 60}` : `60 - 0 = 60`, et `60 < 60` est **faux** : pas d'alerte. La fenêtre est `[t, t + 60[` : la borne de fin est **exclue**.

**Exercice 6**
```cpp
TEST(Niveau, Critique) { EXPECT_EQ("CRITIQUE", nomNiveau(3)); }
TEST(Niveau, Elevee)   { EXPECT_EQ("ELEVEE", nomNiveau(2)); }
TEST(Niveau, Moyenne)  { EXPECT_EQ("MOYENNE", nomNiveau(1)); }
TEST(Niveau, Inattendu){ EXPECT_EQ("MOYENNE", nomNiveau(0)); }
```
Le dernier test **documente** un choix : toute valeur inconnue est traitée comme MOYENNE.

**Exercice 7**
```cpp
#include <iostream>
#include <map>
#include <string>

class RegistreEchecs {
public:
    void enregistrer(const std::string& ip) { echecs_[ip]++; }
    int nombre(const std::string& ip) const {
        auto it = echecs_.find(ip);
        return it == echecs_.end() ? 0 : it->second;
    }
private:
    std::map<std::string, int> echecs_;
};

int main() {
    RegistreEchecs r;
    r.enregistrer("10.0.0.1");
    r.enregistrer("10.0.0.1");
    r.enregistrer("10.0.0.2");
    std::cout << r.nombre("10.0.0.1") << " " << r.nombre("10.0.0.2") << " " << r.nombre("10.0.0.9") << std::endl;
    return 0;
}
```
Affiche `2 1 0`. `nombre` est `const` et n'utilise donc pas `echecs_[ip]` (qui **créerait** l'entrée) mais `find`. Écrire `r.echecs_["10.0.0.1"]` dans `main` ne compile pas : l'attribut est privé.

**Exercice 8**
```cpp
#include <iostream>

class Seuil {
public:
    explicit Seuil(int maximum) : maximum_(maximum) {}
    bool depasse(int valeur) const { return valeur > maximum_; }
private:
    int maximum_;
};

int main() {
    Seuil s(5);
    std::cout << s.depasse(5) << " " << s.depasse(6) << std::endl;
    return 0;
}
```
Affiche `0 1` : 5 ne dépasse pas 5. `Seuil t = 3;` **ne compile pas** (`conversion from 'int' to non-scalar type`) à cause de `explicit` : un simple entier ne devient pas un `Seuil` sans qu'on l'écrive (`Seuil t(3);`).

---

# Aide-mémoire

```
Types      int  long long  double  bool  char  std::string  std::vector<T>  std::map<K,V>
Affichage  std::cout << x << std::endl;      erreurs : std::cerr
Lecture    std::ifstream f("a.txt");  if (!f) {...}  while (std::getline(f, ligne)) {...}
Condition  if (a == b && c != d) {...} else {...}
Boucles    for (std::size_t i = 0; i < v.size(); i++) {...}      while (cond) {...}
Fonction   type nom(const T& lu, U& modifie) { ...; return valeur; }
Texte      s.size() s.empty() s.back() s.pop_back() std::to_string(n) std::stoll(s)
Vecteur    v.push_back(x)  v[i]  v.size()  std::sort(v.begin(), v.end())
Struct     struct S { int a; std::string b; };   s.a   s.b
Classe     class C { public: void m(); private: int x_; };   constructeur : C(int v) : x_(v) {}
Test       TEST(Suite, Nom) { EXPECT_EQ(attendu, obtenu); }
Thread     std::thread t([&]{...}); t.join();   std::lock_guard<std::mutex> g(verrou);
```
