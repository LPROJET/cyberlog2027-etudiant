/**
 * @file arguments.cpp
 * @brief US-12 (bonus) : lecture des options de la ligne de commande.
 */
#include "arguments.h"

// Tests : tests/test_arguments.cpp. Outils : estNombre() dans journal.h.
bool lireArguments(int argc, const char* const argv[], Options& options, std::string& erreur) {
    // TODO 1. Parcourir argv à partir de 1.
    // TODO 2. "--parallele" met options.parallele à true ; "--seuil" et "--fenetre" lisent la valeur suivante
    //         (nombre entier positif, sinon erreur) ; une autre option commençant par "--" est une erreur.
    // TODO 3. Le 1er argument sans "--" est le fichier, le 2e est le rapport ; il faut un fichier.
    // TODO 4. En cas d'erreur, remplir "erreur" et retourner false. Sinon remplir "options".
    (void)argc;
    (void)argv;
    (void)options;
    erreur = "pas encore ecrit";
    return false;
}
