/**
 * @file compromission.cpp
 * @brief US-11 : connexion réussie juste après une force brute.
 */
#include <algorithm>
#include <map>
#include "detection.h"

std::vector<Alerte> detecterSuccesApresEchecs(const std::vector<LogEntry>& entrees,
                                              int seuil, int fenetre) {
    // 1. Regrouper les horodatages des échecs par adresse IP
    std::map<std::string, std::vector<long long> > echecsParIp;
    for (std::size_t i = 0; i < entrees.size(); i++) {
        if (estEchec(entrees[i])) {
            echecsParIp[entrees[i].ip].push_back(entrees[i].horodatage);
        }
    }

    const std::size_t k = (seuil < 1) ? 1 : static_cast<std::size_t>(seuil);
    std::vector<Alerte> alertes;

    std::map<std::string, std::vector<long long> >::iterator it;
    for (it = echecsParIp.begin(); it != echecsParIp.end(); ++it) {
        const std::string& ip = it->first;
        std::vector<long long>& heures = it->second;
        std::sort(heures.begin(), heures.end());

        // 2. Trouver la fin de la première force brute : le k-ième échec d'une série
        //    répartie sur moins de "fenetre" secondes.
        long long finForceBrute = -1;
        for (std::size_t debut = 0; debut + k <= heures.size(); debut++) {
            if (heures[debut + k - 1] - heures[debut] < fenetre) {
                finForceBrute = heures[debut + k - 1];
                break;
            }
        }
        if (finForceBrute < 0) continue;      // pas de force brute pour cette IP

        // 3. Chercher un LOGIN réussi de la même IP, moins de "fenetre" secondes après
        for (std::size_t i = 0; i < entrees.size(); i++) {
            const LogEntry& e = entrees[i];
            if (e.ip == ip && e.evenement == "LOGIN" && e.resultat == "SUCCESS" &&
                e.horodatage >= finForceBrute && e.horodatage < finForceBrute + fenetre) {
                alertes.push_back(creerAlerte(
                    3, "SuccesApresEchecs", ip,
                    "connexion reussie de " + e.utilisateur + " depuis " + ip +
                        " juste apres " + std::to_string(k) + " echecs (compte compromis ?)",
                    e.horodatage));
                break;                        // une seule alerte par IP
            }
        }
    }
    return alertes;
}
