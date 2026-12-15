/**
 * @file rapport.cpp
 * @brief US-06, US-07 et US-08 : écriture du rapport.
 * @todo Doxygen : compléter ce @brief si vous ajoutez des fonctions auxiliaires.
 */
#include "rapport.h"

#include <iomanip>

// Tests : tests/test_rapport.cpp.
// Le format est décrit dans docs/01-cahier-des-charges.md, paragraphe "Format du rapport".
void ecrireRapport(std::ostream& sortie, const std::vector<Alerte>& alertes,
                   int lignesLues, int lignesRejetees, double dureeMs, int maxDetails) {
    // TODO 1. Compter les alertes par niveau (3, 2, 1).
    // TODO 2. Écrire l'en-tête : "=== Rapport CyberLog ===", lignes analysées et rejetées,
    //         ligne "Alertes : N (Critique=.., Elevee=.., Moyenne=..)",
    //         la durée avec std::fixed << std::setprecision(1), puis "--- Detail ---".
    // TODO 3. Écrire les maxDetails premières alertes : [NIVEAU] t=... ip=... regle : message
    // TODO 4. S'il y en a davantage : "... (N alertes supplementaires)".
    (void)sortie;
    (void)alertes;
    (void)lignesLues;
    (void)lignesRejetees;
    (void)dureeMs;
    (void)maxDetails;
}
