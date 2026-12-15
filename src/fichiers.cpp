/**
 * @file fichiers.cpp
 * @brief US-13 : analyse de plusieurs fichiers avec un sémaphore.
 */
#include <fstream>
#include <thread>
#include "journal.h"
#include "parallele.h"

// US-13 : un thread par fichier, au plus "maxSimultanes" en même temps.
std::vector<int> analyserFichiers(const std::vector<std::string>& chemins,
                                  const std::vector<std::string>& listeNoire,
                                  int maxSimultanes, CompteurProtege& rejetsTotal) {
    std::vector<int> resultats(chemins.size(), -1);   // une case par fichier : pas de partage
    Semaphore places(maxSimultanes);
    std::vector<std::thread> threads;

    for (std::size_t i = 0; i < chemins.size(); i++) {
        threads.push_back(std::thread([&, i] {
            places.acquerir();                         // attend une place libre
            std::ifstream fichier(chemins[i]);
            if (fichier) {
                int rejetees = 0;
                std::vector<LogEntry> entrees = lireFlux(fichier, rejetees);
                rejetsTotal.ajouter(rejetees);         // compteur partagé : protégé par le mutex
                resultats[i] = static_cast<int>(analyser(entrees, listeNoire).size());
            }
            places.liberer();                          // rend la place
        }));
    }
    for (std::size_t i = 0; i < threads.size(); i++) threads[i].join();
    return resultats;
}
