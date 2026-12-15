/**
 * @file regles.cpp
 * @brief US-04 (liste noire) et US-05 (hors horaires).
 * @todo Doxygen : compléter ce @brief si vous ajoutez des fonctions auxiliaires.
 */
#include "detection.h"

// Tests : tests/test_regles.cpp.

// US-04 : liste noire (solution de la story, fournie par le point de reprise).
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

// US-05 : connexions hors horaires.
std::vector<Alerte> detecterHorsHoraires(const std::vector<LogEntry>& entrees,
                                         int heureDebut, int heureFin) {
    // TODO 1. Pour chaque entrée qui est un LOGIN réussi (evenement "LOGIN" et resultat "SUCCESS") :
    // TODO 2. calculer heure = heureUtc(e.horodatage) ;
    // TODO 3. si heure < heureDebut ou heure >= heureFin : creerAlerte(1, "HorsHoraires", e.ip, message, e.horodatage)
    //         avec le message  "connexion de " + utilisateur + " a " + heure + " h UTC (hors horaires)".
    std::vector<Alerte> alertes;
    (void)entrees;
    (void)heureDebut;
    (void)heureFin;
    return alertes;
}
