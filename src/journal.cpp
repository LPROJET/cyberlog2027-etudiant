/**
 * @file journal.cpp
 * @brief US-01 et US-02 : lecture du journal.
 */
#include "journal.h"

// Une ligne est valide si elle a 5 champs corrects (voir docs/01-analyse.md).
bool lireLigne(const std::string& ligne, LogEntry& entree) {
    // 1. Enlever le '\r' final des fichiers créés sous Windows
    std::string texte = ligne;
    if (!texte.empty() && texte[texte.size() - 1] == '\r') {
        texte.erase(texte.size() - 1);
    }

    // 2. Il faut exactement 5 champs
    std::vector<std::string> champs = decouper(texte, ';');
    if (champs.size() != 5) return false;

    // 3. Vérifier chaque champ
    if (!estNombre(champs[0])) return false;
    if (champs[1].empty() || champs[2].empty()) return false;

    const std::string& evenement = champs[3];
    if (evenement != "LOGIN" && evenement != "LOGOUT" &&
        evenement != "FILE_ACCESS" && evenement != "SUDO") {
        return false;
    }
    const std::string& resultat = champs[4];
    if (resultat != "SUCCESS" && resultat != "FAIL") return false;

    // 4. Tout est correct : remplir l'entrée
    entree.horodatage = std::stoll(champs[0]);
    entree.ip = champs[1];
    entree.utilisateur = champs[2];
    entree.evenement = evenement;
    entree.resultat = resultat;
    return true;
}

std::vector<LogEntry> lireFlux(std::istream& flux, int& rejetees) {
    std::vector<LogEntry> entrees;
    rejetees = 0;
    std::string ligne;
    while (std::getline(flux, ligne)) {
        if (!ligne.empty() && ligne[ligne.size() - 1] == '\r') {
            ligne.erase(ligne.size() - 1);
        }
        if (ligne.empty()) continue;          // ligne vide : ignorée, non comptée

        LogEntry entree;
        if (lireLigne(ligne, entree)) {
            entrees.push_back(entree);
        } else {
            rejetees++;
        }
    }
    return entrees;
}
