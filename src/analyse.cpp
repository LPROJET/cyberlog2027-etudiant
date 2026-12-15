/**
 * @file analyse.cpp
 * @brief US-06 : assemblage des règles et tri des alertes.
 * @todo Doxygen : ajouter le @brief de la fonction auxiliaire placerAvant().
 */
#include "detection.h"

#include <algorithm>

// US-06, partie tri. Tests : tests/test_regles.cpp (suite Analyser).
std::vector<Alerte> analyser(const std::vector<LogEntry>& entrees,
                             const std::vector<std::string>& listeNoire,
                             int seuil, int fenetre) {
    // TODO 1. Lancer detecterForceBrute(entrees, seuil, fenetre), detecterListeNoire et
    //         detecterHorsHoraires, et ajouter toutes les alertes dans un même vecteur (insert).
    // TODO 2. Écrire une fonction  static bool placerAvant(const Alerte& a, const Alerte& b)
    //         (niveau le plus grave d'abord, puis horodatage le plus ancien) au-dessus de analyser.
    // TODO 3. Trier avec std::stable_sort(debut, fin, placerAvant).
    // (La 4e règle, detecterSuccesApresEchecs, sera ajoutée avec la story US-11.)
    std::vector<Alerte> toutes;
    (void)entrees;
    (void)listeNoire;
    (void)seuil;
    (void)fenetre;
    return toutes;
}
