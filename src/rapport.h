/**
 * @file rapport.h
 * @brief Écriture du rapport d'alertes (US-06).
 */
#pragma once
#include <ostream>
#include <vector>
#include "detection.h"

/**
 * @brief Écrit le rapport (voir le format dans docs/01-analyse.md).
 * @param sortie Où écrire : `std::cout` ou un fichier.
 * @param alertes Les alertes, déjà triées.
 * @param lignesLues Nombre de lignes valides lues.
 * @param lignesRejetees Nombre de lignes invalides.
 * @param dureeMs Durée de l'analyse, en millisecondes.
 * @param maxDetails Seules les `maxDetails` premières alertes sont détaillées.
 */
void ecrireRapport(std::ostream& sortie, const std::vector<Alerte>& alertes,
                   int lignesLues, int lignesRejetees, double dureeMs,
                   int maxDetails = 20);
