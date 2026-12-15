/**
 * @file parallele.h
 * @brief Analyse en parallèle avec des threads et sur plusieurs fichiers (US-13).
 */
#pragma once
#include <string>
#include <vector>
#include "compteur.h"
#include "detection.h"
#include "semaphore.h"

/**
 * @brief Même résultat que analyser(), mais chaque règle tourne dans son propre thread.
 * @param entrees Le journal.
 * @param listeNoire Les adresses IP interdites.
 * @param seuil Seuil de la force brute.
 * @param fenetre Fenêtre de la force brute, en secondes.
 * @return Toutes les alertes, triées comme analyser().
 */
std::vector<Alerte> analyserEnParallele(const std::vector<LogEntry>& entrees,
                                        const std::vector<std::string>& listeNoire,
                                        int seuil = 5, int fenetre = 60);

/**
 * @brief Analyse plusieurs fichiers en même temps, avec au plus `maxSimultanes` threads (US-13).
 *
 * Un sémaphore limite le nombre de fichiers analysés en même temps. Le total des lignes
 * rejetées est cumulé dans un compteur protégé par un mutex.
 * @param chemins Les fichiers à analyser.
 * @param listeNoire Les adresses IP interdites.
 * @param maxSimultanes Nombre maximal de fichiers analysés en même temps.
 * @param[in,out] rejetsTotal Reçoit le cumul des lignes rejetées.
 * @return Pour chaque fichier, son nombre d'alertes, ou -1 s'il est introuvable.
 */
std::vector<int> analyserFichiers(const std::vector<std::string>& chemins,
                                  const std::vector<std::string>& listeNoire,
                                  int maxSimultanes, CompteurProtege& rejetsTotal);
