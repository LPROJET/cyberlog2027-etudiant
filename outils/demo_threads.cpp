/**
 * @file demo_threads.cpp
 * @brief Démonstrations : data race, mutex et sémaphore (US-13, US-14).
 */
// Démonstrations : course aux données (data race), mutex, sémaphore.
// Usage : demo_threads
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>
#include "compteur.h"
#include "semaphore.h"

/// Nombre de threads qui incrémentent le compteur.
static const int NB_THREADS = 4;
/// Nombre d'incrémentations par thread.
static const int NB_AJOUTS = 100000;

// Démo 1 : un compteur SANS protection. Le résultat peut être faux (ou, par chance, juste :
// c'est ce qui rend les "data races" dangereuses). ThreadSanitizer la détecte à coup sûr.
/// Démo 1 : compteur sans protection (résultat incertain).
static int compteurSansProtection() {
    int total = 0;
    std::vector<std::thread> threads;
    for (int i = 0; i < NB_THREADS; i++) {
        threads.push_back(std::thread([&total] {
            for (int k = 0; k < NB_AJOUTS; k++) total++;
        }));
    }
    for (std::size_t i = 0; i < threads.size(); i++) threads[i].join();
    return total;
}

// Démo 2 : le même compteur, protégé par un mutex.
/// Démo 2 : le même compteur protégé par un mutex.
static int compteurAvecMutex() {
    CompteurProtege total;
    std::vector<std::thread> threads;
    for (int i = 0; i < NB_THREADS; i++) {
        threads.push_back(std::thread([&total] {
            for (int k = 0; k < NB_AJOUTS; k++) total.ajouter(1);
        }));
    }
    for (std::size_t i = 0; i < threads.size(); i++) threads[i].join();
    return total.valeur();
}

// Démo 3 : un parking de 2 places pour 5 voitures.
/// Démo 3 : un parking de 2 places pour 5 voitures (sémaphore).
static void parking() {
    Semaphore places(2);
    std::mutex ecran;
    auto debut = std::chrono::steady_clock::now();
    std::vector<std::thread> voitures;
    for (int v = 1; v <= 5; v++) {
        voitures.push_back(std::thread([&, v] {
            places.acquerir();
            { std::lock_guard<std::mutex> g(ecran); std::cout << "  voiture " << v << " entre\n"; }
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            { std::lock_guard<std::mutex> g(ecran); std::cout << "  voiture " << v << " sort\n"; }
            places.liberer();
        }));
    }
    for (std::size_t i = 0; i < voitures.size(); i++) voitures[i].join();
    std::chrono::duration<double, std::milli> ms = std::chrono::steady_clock::now() - debut;
    std::cout << "  duree totale : " << static_cast<int>(ms.count()) << " ms (3 vagues de 200 ms)\n";
}

/// Point d'entrée : lance les trois démonstrations.
int main() {
    const int attendu = NB_THREADS * NB_AJOUTS;
    std::cout << "1. Sans protection : " << compteurSansProtection() << " (attendu " << attendu << ")\n";
    std::cout << "2. Avec mutex      : " << compteurAvecMutex() << " (attendu " << attendu << ")\n";
    std::cout << "3. Parking (2 places, 5 voitures) :\n";
    parking();
    return 0;
}
