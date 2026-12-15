/**
 * @file journal.h
 * @brief Lecture du journal de connexions (US-01, US-02) et petits outils fournis.
 *
 * Format d'une ligne du fichier : `horodatage;ip;utilisateur;evenement;resultat`
 */
#pragma once
#include <istream>
#include <sstream>
#include <string>
#include <vector>

/**
 * @brief Une ligne du journal de connexions.
 */
struct LogEntry {
    long long horodatage = 0;   ///< Secondes depuis le 01/01/1970 00:00 UTC.
    std::string ip;             ///< Adresse IP source, par exemple "10.0.0.5".
    std::string utilisateur;    ///< Nom de l'utilisateur concerné.
    std::string evenement;      ///< LOGIN, LOGOUT, FILE_ACCESS ou SUDO.
    std::string resultat;       ///< SUCCESS ou FAIL.
};

// ---------- Outils fournis (inutile de les modifier) ----------

/**
 * @brief Donne l'heure UTC d'un horodatage.
 * @param horodatage Secondes depuis le 01/01/1970 00:00 UTC.
 * @return L'heure, de 0 à 23.
 */
inline int heureUtc(long long horodatage) {
    return static_cast<int>((horodatage % 86400) / 3600);
}

/**
 * @brief Découpe un texte à chaque séparateur : "a;b;c" donne {"a", "b", "c"}.
 * @param texte Le texte à découper.
 * @param separateur Le caractère qui sépare les champs.
 * @return Les champs, dans l'ordre.
 */
inline std::vector<std::string> decouper(const std::string& texte, char separateur) {
    std::vector<std::string> champs;
    std::string champ;
    std::istringstream flux(texte);
    while (std::getline(flux, champ, separateur)) {
        champs.push_back(champ);
    }
    return champs;
}

/**
 * @brief Teste si un texte ne contient que des chiffres.
 * @param texte Le texte à tester (18 chiffres au maximum).
 * @return true si le texte est un nombre entier positif.
 */
inline bool estNombre(const std::string& texte) {
    if (texte.empty() || texte.size() > 18) return false;
    for (std::size_t i = 0; i < texte.size(); i++) {
        if (texte[i] < '0' || texte[i] > '9') return false;
    }
    return true;
}

// ---------- À écrire ----------

/**
 * @brief Lit une ligne du journal (US-01).
 * @param ligne La ligne de texte, avec ou sans '\r' final.
 * @param[out] entree Remplie seulement si la ligne est valide.
 * @return true si la ligne est valide (5 champs corrects), false sinon.
 */
bool lireLigne(const std::string& ligne, LogEntry& entree);

/**
 * @brief Lit tout un flux : un fichier ou un texte en mémoire (US-02).
 *
 * Les lignes vides sont ignorées et ne sont pas comptées comme rejetées.
 * @param flux Le flux à lire.
 * @param[out] rejetees Reçoit le nombre de lignes invalides.
 * @return Les entrées valides, dans l'ordre du fichier.
 */
std::vector<LogEntry> lireFlux(std::istream& flux, int& rejetees);
