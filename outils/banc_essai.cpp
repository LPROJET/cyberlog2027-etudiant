/**
 * @file banc_essai.cpp
 * @brief Mesure le temps des versions simple et rapide de la force brute (US-09).
 */
// Banc d'essai : compare la version simple et la version rapide de la force brute.
// Usage : banc_essai <fichier.log>
#include <fstream>
#include <iostream>
#include "chrono_simple.h"
#include "detection.h"
#include "journal.h"

/// Point d'entrée : `banc_essai <fichier.log>`.
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage : banc_essai <fichier.log>\n";
        return 1;
    }
    std::ifstream fichier(argv[1]);
    if (!fichier) {
        std::cerr << "Fichier introuvable : " << argv[1] << "\n";
        return 1;
    }
    int rejetees = 0;
    std::vector<LogEntry> entrees = lireFlux(fichier, rejetees);

    Chrono chronoSimple;
    std::vector<Alerte> alertesSimple = detecterForceBruteSimple(entrees);
    double msSimple = chronoSimple.millisecondes();

    Chrono chronoRapide;
    std::vector<Alerte> alertesRapide = detecterForceBrute(entrees);
    double msRapide = chronoRapide.millisecondes();

    std::cout << "lignes=" << entrees.size()
              << "  simple=" << msSimple << " ms"
              << "  rapide=" << msRapide << " ms"
              << "  alertes(simple/rapide)=" << alertesSimple.size() << "/"
              << alertesRapide.size() << "\n";
    return 0;
}
