/**
 * @file forcebrute.cpp
 * @brief US-03 : force brute, version simple.
 * @todo Doxygen : compléter ce @brief si vous ajoutez des fonctions auxiliaires.
 */
#include "detection.h"

// Tests : tests/test_forcebrute.cpp.
std::vector<Alerte> detecterForceBruteSimple(const std::vector<LogEntry>& entrees,
                                             int seuil, int fenetre) {
    // TODO 1. Créer le vecteur d'alertes et un vecteur ipDejaSignalees (std::vector<std::string>).
    // TODO 2. Pour chaque entrée e : passer si ce n'est pas un échec (estEchec) ou si son IP
    //         est déjà signalée (contient(ipDejaSignalees, e.ip)).
    // TODO 3. Compter, en reparcourant TOUT le journal, les échecs "autre" de la même IP avec
    //         e.horodatage <= autre.horodatage < e.horodatage + fenetre.
    // TODO 4. Si compte >= seuil : ajouter creerAlerte(2, "ForceBrute", e.ip, message, e.horodatage)
    //         avec le message  compte + " echecs de connexion en " + fenetre + " s depuis " + ip
    //         (std::to_string pour les nombres), puis mémoriser l'IP.
    std::vector<Alerte> alertes;
    (void)entrees;
    (void)seuil;
    (void)fenetre;
    return alertes;
}
