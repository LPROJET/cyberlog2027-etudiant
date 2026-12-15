/**
 * @file compteur.cpp
 * @brief Le compteur protégé par un mutex (US-13).
 */
#include "compteur.h"

void CompteurProtege::ajouter(int n) {
    std::lock_guard<std::mutex> garde(verrou_);   // verrouille ici, déverrouille à la sortie
    total_ += n;
}

int CompteurProtege::valeur() const {
    std::lock_guard<std::mutex> garde(verrou_);
    return total_;
}
