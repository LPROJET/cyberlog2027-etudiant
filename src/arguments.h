/**
 * @file arguments.h
 * @brief Lecture des options de la ligne de commande de cyberlog (US-12, bonus).
 */
#pragma once
#include <string>

/**
 * @brief Les choix de l'utilisateur, lus sur la ligne de commande.
 */
struct Options {
    std::string fichier;     ///< Le journal à analyser (obligatoire).
    std::string rapport;     ///< Le fichier du rapport ; vide pour écrire à l'écran.
    int seuil = 5;           ///< Option `--seuil N` : échecs qui déclenchent une force brute.
    int fenetre = 60;        ///< Option `--fenetre S` : durée de la fenêtre, en secondes.
    bool parallele = false;  ///< Option `--parallele` : une règle par thread.
};

/**
 * @brief Lit la ligne de commande : `cyberlog <fichier.log> [rapport.txt] [options]`.
 * @param argc Nombre d'arguments, comme dans main().
 * @param argv Les arguments, comme dans main() ; argv[0] est le nom du programme.
 * @param[out] options Remplie si la lecture réussit.
 * @param[out] erreur Reçoit un message d'explication si la lecture échoue.
 * @return true si la ligne de commande est correcte, false sinon.
 */
bool lireArguments(int argc, const char* const argv[], Options& options, std::string& erreur);
