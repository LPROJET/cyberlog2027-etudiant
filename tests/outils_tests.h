#pragma once
#include <string>
#include <vector>
#include "detection.h"
#include "journal.h"

// Fabrique une entrée de journal en une ligne.
inline LogEntry creer(long long horodatage, const std::string& ip, const std::string& utilisateur,
                      const std::string& evenement, const std::string& resultat) {
    LogEntry e;
    e.horodatage = horodatage;
    e.ip = ip;
    e.utilisateur = utilisateur;
    e.evenement = evenement;
    e.resultat = resultat;
    return e;
}

inline LogEntry echec(long long t, const std::string& ip = "10.0.0.1") {
    return creer(t, ip, "root", "LOGIN", "FAIL");
}

// Fabrique une liste d'échecs de la même IP aux instants donnés.
inline std::vector<LogEntry> echecs(const std::vector<long long>& instants,
                                    const std::string& ip = "10.0.0.1") {
    std::vector<LogEntry> v;
    for (std::size_t i = 0; i < instants.size(); i++) v.push_back(echec(instants[i], ip));
    return v;
}

inline int nb(const std::vector<Alerte>& alertes) {
    return static_cast<int>(alertes.size());
}

