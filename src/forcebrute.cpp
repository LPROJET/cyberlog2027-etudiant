/**
 * @file forcebrute.cpp
 * @brief US-03 : force brute, version simple.
 */
#include "detection.h"

// US-03 : force brute, version SIMPLE (lente mais facile à comprendre).
std::vector<Alerte> detecterForceBruteSimple(const std::vector<LogEntry>& entrees,
                                             int seuil, int fenetre) {
    std::vector<Alerte> alertes;
    std::vector<std::string> ipDejaSignalees;

    for (std::size_t i = 0; i < entrees.size(); i++) {
        const LogEntry& e = entrees[i];
        if (!estEchec(e) || contient(ipDejaSignalees, e.ip)) continue;

        // Combien d'échecs de la même IP dans [e.horodatage, e.horodatage + fenetre[ ?
        int compte = 0;
        for (std::size_t j = 0; j < entrees.size(); j++) {
            const LogEntry& autre = entrees[j];
            if (estEchec(autre) && autre.ip == e.ip &&
                autre.horodatage >= e.horodatage &&
                autre.horodatage < e.horodatage + fenetre) {
                compte++;
            }
        }

        if (compte >= seuil) {
            alertes.push_back(creerAlerte(
                2, "ForceBrute", e.ip,
                std::to_string(compte) + " echecs de connexion en " +
                    std::to_string(fenetre) + " s depuis " + e.ip,
                e.horodatage));
            ipDejaSignalees.push_back(e.ip);
        }
    }
    return alertes;
}
