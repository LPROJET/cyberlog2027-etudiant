/**
 * @file analyse.cpp
 * @brief US-06 : assemblage des règles et tri des alertes.
 */
#include "detection.h"

#include <algorithm>

/// Vrai si l'alerte a doit être placée avant l'alerte b.
static bool placerAvant(const Alerte& a, const Alerte& b) {
    if (a.niveau != b.niveau) return a.niveau > b.niveau;   // les plus graves d'abord
    return a.horodatage < b.horodatage;                     // puis les plus anciennes
}

std::vector<Alerte> analyser(const std::vector<LogEntry>& entrees,
                             const std::vector<std::string>& listeNoire,
                             int seuil, int fenetre) {
    std::vector<Alerte> toutes;

    std::vector<Alerte> a = detecterForceBrute(entrees, seuil, fenetre);
    toutes.insert(toutes.end(), a.begin(), a.end());

    a = detecterListeNoire(entrees, listeNoire);
    toutes.insert(toutes.end(), a.begin(), a.end());

    a = detecterHorsHoraires(entrees);
    toutes.insert(toutes.end(), a.begin(), a.end());

    a = detecterSuccesApresEchecs(entrees, seuil, fenetre);
    toutes.insert(toutes.end(), a.begin(), a.end());

    std::stable_sort(toutes.begin(), toutes.end(), placerAvant);
    return toutes;
}
