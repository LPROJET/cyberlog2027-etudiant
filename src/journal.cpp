/**
 * @file journal.cpp
 * @brief US-01 et US-02 : lecture du journal.
 * @todo Doxygen : ajouter ici le @brief de chaque fonction auxiliaire que vous écrivez.
 */
#include "journal.h"

// Les tests sont dans tests/test_journal.cpp : lisez-les d'abord !
// Outils fournis dans journal.h : decouper(), estNombre().

// US-02 : retourne true si la ligne est valide ; "entree" est alors remplie.
// VERSION MINIMALE fournie : elle accepte toute ligne de 5 champs. À rendre stricte (US-02).
bool lireLigne(const std::string& ligne, LogEntry& entree) {
    // TODO 1. (US-02) Copier la ligne dans une variable et enlever le '\r' final s'il existe.
    std::vector<std::string> champs = decouper(ligne, ';');
    if (champs.size() != 5) return false;
    // TODO 2. (US-02) Champ 0 : estNombre(...) ; champs 1 et 2 : non vides.
    // TODO 3. (US-02) Champ 3 : LOGIN, LOGOUT, FILE_ACCESS ou SUDO ; champ 4 : SUCCESS ou FAIL.
    entree.horodatage = std::stoll(champs[0]);   // plante si le champ 0 n'est pas un nombre !
    entree.ip = champs[1];
    entree.utilisateur = champs[2];
    entree.evenement = champs[3];
    entree.resultat = champs[4];
    return true;
}

// US-01 : lit toutes les lignes d'un flux. "rejetees" = nombre de lignes invalides.
std::vector<LogEntry> lireFlux(std::istream& flux, int& rejetees) {
    // TODO 1. Mettre rejetees à 0.
    // TODO 2. Lire chaque ligne avec std::getline(flux, ligne).
    // TODO 3. Enlever le '\r' final ; ignorer les lignes vides SANS les compter.
    // TODO 4. Appeler lireLigne : si c'est valide, ajouter l'entrée au vecteur, sinon rejetees++.
    std::vector<LogEntry> entrees;
    rejetees = 0;
    (void)flux;
    return entrees;
}
