/**
 * @file rapport.cpp
 * @brief US-06 : écriture du rapport.
 */
#include "rapport.h"

#include <iomanip>

void ecrireRapport(std::ostream& sortie, const std::vector<Alerte>& alertes,
                   int lignesLues, int lignesRejetees, double dureeMs, int maxDetails) {
    // Compter les alertes par niveau
    int critique = 0, elevee = 0, moyenne = 0;
    for (std::size_t i = 0; i < alertes.size(); i++) {
        if (alertes[i].niveau == 3) critique++;
        else if (alertes[i].niveau == 2) elevee++;
        else moyenne++;
    }

    sortie << "=== Rapport CyberLog ===\n";
    sortie << "Lignes analysees : " << lignesLues << "\n";
    sortie << "Lignes rejetees : " << lignesRejetees << "\n";
    sortie << "Alertes : " << alertes.size() << " (Critique=" << critique
           << ", Elevee=" << elevee << ", Moyenne=" << moyenne << ")\n";
    sortie << "Duree d'analyse : " << std::fixed << std::setprecision(1) << dureeMs << " ms\n";
    sortie << "--- Detail ---\n";

    int affichees = 0;
    for (std::size_t i = 0; i < alertes.size() && affichees < maxDetails; i++) {
        const Alerte& a = alertes[i];
        sortie << "[" << nomNiveau(a.niveau) << "] t=" << a.horodatage << " ip=" << a.ip
               << " " << a.regle << " : " << a.message << "\n";
        affichees++;
    }
    if (static_cast<int>(alertes.size()) > maxDetails) {
        sortie << "... (" << (static_cast<int>(alertes.size()) - maxDetails)
               << " alertes supplementaires)\n";
    }
}
