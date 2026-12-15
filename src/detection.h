/**
 * @file detection.h
 * @brief Les règles de détection d'alertes de sécurité (US-03, US-04, US-05, US-06, US-11).
 */
#pragma once
#include <string>
#include <vector>
#include "journal.h"

/**
 * @brief Une alerte de sécurité.
 */
struct Alerte {
    int niveau;               ///< 3 = CRITIQUE, 2 = ELEVEE, 1 = MOYENNE.
    std::string regle;        ///< ForceBrute, ListeNoire, HorsHoraires ou SuccesApresEchecs.
    std::string ip;           ///< Adresse IP concernée.
    std::string message;      ///< Phrase qui explique l'alerte.
    long long horodatage;     ///< Instant de l'événement qui a déclenché l'alerte.
};

// ---------- Outils fournis (inutile de les modifier) ----------

/**
 * @brief Teste si une entrée est une tentative de connexion échouée.
 * @param e L'entrée du journal.
 * @return true pour un LOGIN dont le résultat est FAIL.
 */
inline bool estEchec(const LogEntry& e) {
    return e.evenement == "LOGIN" && e.resultat == "FAIL";
}

/**
 * @brief Cherche une valeur dans une liste de textes.
 * @param liste La liste où chercher.
 * @param valeur La valeur cherchée.
 * @return true si la valeur est dans la liste.
 */
inline bool contient(const std::vector<std::string>& liste, const std::string& valeur) {
    for (std::size_t i = 0; i < liste.size(); i++) {
        if (liste[i] == valeur) return true;
    }
    return false;
}

/**
 * @brief Fabrique une alerte en une ligne.
 * @param niveau Le niveau de gravité (1 à 3).
 * @param regle Le nom de la règle qui a détecté l'alerte.
 * @param ip L'adresse IP concernée.
 * @param message La phrase d'explication.
 * @param horodatage L'instant de l'événement.
 * @return L'alerte construite.
 */
inline Alerte creerAlerte(int niveau, const std::string& regle, const std::string& ip,
                          const std::string& message, long long horodatage) {
    Alerte a;
    a.niveau = niveau;
    a.regle = regle;
    a.ip = ip;
    a.message = message;
    a.horodatage = horodatage;
    return a;
}

/**
 * @brief Donne le nom d'un niveau.
 * @param niveau 3, 2 ou 1.
 * @return "CRITIQUE", "ELEVEE" ou "MOYENNE".
 */
std::string nomNiveau(int niveau);

// ---------- À écrire ----------

/**
 * @brief Force brute, version simple et lente (US-03).
 *
 * Au moins `seuil` échecs de LOGIN depuis la même IP dans une fenêtre de `fenetre` secondes
 * [debut, debut + fenetre[. Une seule alerte par IP, de niveau 2. Pour chaque échec, on
 * parcourt tout le journal.
 * @param entrees Le journal.
 * @param seuil Nombre d'échecs qui déclenche l'alerte.
 * @param fenetre Durée de la fenêtre, en secondes.
 * @return Les alertes de niveau 2.
 */
std::vector<Alerte> detecterForceBruteSimple(const std::vector<LogEntry>& entrees,
                                             int seuil = 5, int fenetre = 60);

/**
 * @brief Force brute, version rapide (US-09) : les échecs sont regroupés par IP.
 *
 * Donne le même résultat que detecterForceBruteSimple().
 * @param entrees Le journal.
 * @param seuil Nombre d'échecs qui déclenche l'alerte.
 * @param fenetre Durée de la fenêtre, en secondes.
 * @return Les alertes de niveau 2.
 */
std::vector<Alerte> detecterForceBrute(const std::vector<LogEntry>& entrees,
                                       int seuil = 5, int fenetre = 60);

/**
 * @brief Liste noire (US-04) : une alerte de niveau 3 par IP de la liste noire rencontrée.
 * @param entrees Le journal.
 * @param listeNoire Les adresses IP interdites.
 * @return Les alertes de niveau 3.
 */
std::vector<Alerte> detecterListeNoire(const std::vector<LogEntry>& entrees,
                                       const std::vector<std::string>& listeNoire);

/**
 * @brief Hors horaires (US-05) : un LOGIN réussi hors de la plage autorisée.
 *
 * L'heure UTC doit être < heureDebut ou >= heureFin. Une alerte de niveau 1 par connexion.
 * @param entrees Le journal.
 * @param heureDebut Première heure autorisée.
 * @param heureFin Première heure interdite le soir.
 * @return Les alertes de niveau 1.
 */
std::vector<Alerte> detecterHorsHoraires(const std::vector<LogEntry>& entrees,
                                         int heureDebut = 7, int heureFin = 20);

/**
 * @brief Succès après échecs (US-11) : une connexion réussie juste après une force brute.
 *
 * Quand une IP atteint `seuil` échecs en moins de `fenetre` secondes, puis réussit un LOGIN
 * moins de `fenetre` secondes après le dernier de ces échecs, le compte est
 * probablement compromis. Une seule alerte par IP, de niveau 3.
 * @param entrees Le journal.
 * @param seuil Nombre d'échecs qui forme une force brute.
 * @param fenetre Durée de la fenêtre, en secondes.
 * @return Les alertes de niveau 3.
 */
std::vector<Alerte> detecterSuccesApresEchecs(const std::vector<LogEntry>& entrees,
                                              int seuil = 5, int fenetre = 60);

/**
 * @brief Lance toutes les règles et trie les alertes (US-06).
 *
 * Tri : niveau décroissant, puis horodatage croissant.
 * @param entrees Le journal.
 * @param listeNoire Les adresses IP interdites.
 * @param seuil Seuil de la force brute.
 * @param fenetre Fenêtre de la force brute, en secondes.
 * @return Toutes les alertes, triées.
 */
std::vector<Alerte> analyser(const std::vector<LogEntry>& entrees,
                             const std::vector<std::string>& listeNoire,
                             int seuil = 5, int fenetre = 60);
