/**
 * @file forcebrute_rapide.cpp
 * @brief US-09 (bonus) : force brute, version rapide.
 */
#include "detection.h"

#include <algorithm>
#include <map>

// US-09 (bonus) : version RAPIDE. Pour l'instant elle appelle la version simple.
std::vector<Alerte> detecterForceBrute(const std::vector<LogEntry>& entrees,
                                       int seuil, int fenetre) {
    // TODO 1. Regrouper les horodatages des échecs par IP : std::map<std::string, std::vector<long long> >.
    // TODO 2. Pour chaque IP : trier ses horodatages (std::sort).
    // TODO 3. Pour chaque position "debut" : si heures[debut + seuil - 1] - heures[debut] < fenetre,
    //         il y a "seuil" échecs dans la fenêtre : alerte (même message que la version simple :
    //         compter aussi les échecs suivants qui restent dans la fenêtre), puis passer à l'IP suivante.
    // TODO 4. Supprimer l'appel ci-dessous et lancer les tests de test_performance.cpp.
    return detecterForceBruteSimple(entrees, seuil, fenetre);
}
