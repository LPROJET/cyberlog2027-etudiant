/**
 * @file regles.cpp
 * @brief US-04 (liste noire) et US-05 (hors horaires).
 */
#include "detection.h"

// US-04 : liste noire. US-05 : connexions hors horaires.
std::vector<Alerte> detecterListeNoire(const std::vector<LogEntry>& entrees,
                                       const std::vector<std::string>& listeNoire) {
    std::vector<Alerte> alertes;
    std::vector<std::string> ipDejaSignalees;

    for (std::size_t i = 0; i < entrees.size(); i++) {
        const LogEntry& e = entrees[i];
        if (contient(listeNoire, e.ip) && !contient(ipDejaSignalees, e.ip)) {
            alertes.push_back(creerAlerte(3, "ListeNoire", e.ip,
                                          "adresse IP de la liste noire : " + e.ip,
                                          e.horodatage));
            ipDejaSignalees.push_back(e.ip);
        }
    }
    return alertes;
}

std::vector<Alerte> detecterHorsHoraires(const std::vector<LogEntry>& entrees,
                                         int heureDebut, int heureFin) {
    std::vector<Alerte> alertes;
    for (std::size_t i = 0; i < entrees.size(); i++) {
        const LogEntry& e = entrees[i];
        if (e.evenement == "LOGIN" && e.resultat == "SUCCESS") {
            int heure = heureUtc(e.horodatage);
            if (heure < heureDebut || heure >= heureFin) {
                alertes.push_back(creerAlerte(
                    1, "HorsHoraires", e.ip,
                    "connexion de " + e.utilisateur + " a " + std::to_string(heure) +
                        " h UTC (hors horaires)",
                    e.horodatage));
            }
        }
    }
    return alertes;
}
