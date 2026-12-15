/**
 * @file semaphore.h
 * @brief Un sémaphore écrit en C++17 (US-13).
 */
#pragma once
#include <condition_variable>
#include <mutex>

/**
 * @brief Un sémaphore compte des « places ».
 *
 * acquerir() prend une place (et attend s'il n'y en a plus), liberer() la rend.
 * C++20 fournit `std::counting_semaphore` ; ici on l'écrit en C++17.
 */
class Semaphore {
public:
    /**
     * @brief Crée un sémaphore.
     * @param places Nombre de places disponibles au départ.
     */
    explicit Semaphore(int places) : places_(places) {}

    /// Prend une place. Le thread s'endort tant qu'il n'y en a plus.
    void acquerir();

    /// Rend une place et réveille un thread qui attend.
    void liberer();

private:
    int places_;
    std::mutex verrou_;
    std::condition_variable attente_;
};
