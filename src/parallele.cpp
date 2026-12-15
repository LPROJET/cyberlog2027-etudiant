/**
 * @file parallele.cpp
 * @brief US-13 : une règle de détection par thread.
 */
#include "parallele.h"

#include <algorithm>
#include <thread>

// Quatre threads, quatre vecteurs séparés : aucune donnée partagée en écriture.
std::vector<Alerte> analyserEnParallele(const std::vector<LogEntry>& entrees,
                                        const std::vector<std::string>& listeNoire,
                                        int seuil, int fenetre) {
    std::vector<Alerte> forceBrute, listeNoireAlertes, horsHoraires, compromission;

    std::thread t1([&] { forceBrute = detecterForceBrute(entrees, seuil, fenetre); });
    std::thread t2([&] { listeNoireAlertes = detecterListeNoire(entrees, listeNoire); });
    std::thread t3([&] { horsHoraires = detecterHorsHoraires(entrees); });
    std::thread t4([&] { compromission = detecterSuccesApresEchecs(entrees, seuil, fenetre); });

    t1.join();   // on attend la fin de chaque thread AVANT de lire leurs résultats
    t2.join();
    t3.join();
    t4.join();

    std::vector<Alerte> toutes;
    toutes.insert(toutes.end(), forceBrute.begin(), forceBrute.end());
    toutes.insert(toutes.end(), listeNoireAlertes.begin(), listeNoireAlertes.end());
    toutes.insert(toutes.end(), horsHoraires.begin(), horsHoraires.end());
    toutes.insert(toutes.end(), compromission.begin(), compromission.end());
    std::stable_sort(toutes.begin(), toutes.end(), [](const Alerte& a, const Alerte& b) {
        if (a.niveau != b.niveau) return a.niveau > b.niveau;
        return a.horodatage < b.horodatage;
    });
    return toutes;
}
