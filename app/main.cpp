/**
 * @file main.cpp
 * @brief Programme principal : `cyberlog <fichier.log> [rapport.txt]`.
 */
#include <fstream>
#include <iostream>
#include "chrono_simple.h"
#include "detection.h"
#include "journal.h"
#include "rapport.h"

int main(int argc, char* argv[]) {
    // 1. Vérifier les arguments
    if (argc < 2) {
        std::cerr << "Usage : cyberlog <fichier.log> [rapport.txt]\n";
        return 1;
    }

    // 2. Ouvrir le fichier du journal
    std::ifstream fichier(argv[1]);
    if (!fichier) {
        std::cerr << "Erreur : impossible d'ouvrir " << argv[1] << "\n";
        return 1;
    }

    // 3. Lire le journal
    int rejetees = 0;
    std::vector<LogEntry> entrees = lireFlux(fichier, rejetees);

    // 4. Analyser (en mesurant la durée)
    std::vector<std::string> listeNoire;
    listeNoire.push_back("203.0.113.66");
    listeNoire.push_back("198.51.100.23");

    Chrono chrono;
    std::vector<Alerte> alertes = analyser(entrees, listeNoire);
    double dureeMs = chrono.millisecondes();

    // 5. Écrire le rapport : dans un fichier si un 2e argument est donné, sinon à l'écran
    int lignesLues = static_cast<int>(entrees.size());
    if (argc >= 3) {
        std::ofstream sortie(argv[2]);
        if (!sortie) {
            std::cerr << "Erreur : impossible d'ecrire " << argv[2] << "\n";
            return 1;
        }
        ecrireRapport(sortie, alertes, lignesLues, rejetees, dureeMs);
    } else {
        ecrireRapport(std::cout, alertes, lignesLues, rejetees, dureeMs);
    }
    return 0;
}
