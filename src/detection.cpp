/**
 * @file detection.cpp
 * @brief Outil fourni : nomNiveau.
 */
#include "detection.h"

// Outil fourni : transforme un niveau en texte.
std::string nomNiveau(int niveau) {
    if (niveau == 3) return "CRITIQUE";
    if (niveau == 2) return "ELEVEE";
    return "MOYENNE";
}
