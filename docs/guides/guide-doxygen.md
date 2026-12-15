# Guide : documenter le code avec Doxygen (à lire avant le 13/01)

**Doxygen** lit les commentaires `/** ... */` placés avant les fonctions et génère un site HTML.

## 1. Les balises utiles
```cpp
/**
 * @brief Une phrase : ce que fait la fonction.
 * @param ligne Le texte à analyser.
 * @param entree L'entrée remplie si la ligne est valide.
 * @return `true` si la ligne est valide.
 * @note Les fins de ligne Windows sont acceptées.
 */
bool lireLigne(const std::string& ligne, LogEntry& entree);
```
En tête de fichier : `@file nom.h` et `@brief`. Une chose non terminée : `@todo`.

## 2. Générer la documentation
- Linux ou poste avec Doxygen : `doxygen Doxyfile` à la racine ; ouvrir `docs/doxygen/html/index.html`.
- Avec CMake : `cmake --build build --target doc`.
- **Dans la CI** : le job *Documentation* génère le site et l'envoie comme artefact `documentation-doxygen` avec la liste des avertissements (`doxygen-avertissements.txt`). Téléchargez-le depuis l'onglet *Actions*.

## 3. Règle de l'équipe (Definition of Done)
Toute fonction **publique** que vous écrivez ou modifiez porte `@brief`, `@param` et `@return`. Zéro avertissement Doxygen sur votre code.

## 4. Pièges
- `/* ... */` (une seule étoile) n'est pas lu : il faut `/**`.
- Un `@param` dont le nom ne correspond pas à la fonction donne un avertissement.
- Ne commentez pas l'évidence (`i++ // ajoute 1`) : expliquez le **pourquoi**.

## 5. À la soutenance
Montrez une page de la documentation générée pour **votre** fonction.
