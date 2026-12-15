/**
 * @file chrono_simple.h
 * @brief Un chronomètre simple pour mesurer une durée.
 */
#pragma once
#include <chrono>

/**
 * @brief Chronomètre : on le crée au début, puis millisecondes() donne le temps écoulé.
 *
 * @code
 * Chrono chrono;
 * // ... travail ...
 * double duree = chrono.millisecondes();
 * @endcode
 */
class Chrono {
public:
    /// Démarre le chronomètre.
    Chrono() : debut_(std::chrono::steady_clock::now()) {}

    /**
     * @brief Donne le temps écoulé depuis la création.
     * @return Le temps écoulé, en millisecondes.
     */
    double millisecondes() const {
        std::chrono::duration<double, std::milli> ecoule =
            std::chrono::steady_clock::now() - debut_;
        return ecoule.count();
    }

private:
    std::chrono::steady_clock::time_point debut_;
};
