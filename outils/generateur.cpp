/**
 * @file generateur.cpp
 * @brief Génère un journal de test de la taille demandée.
 */
// Générateur de journaux de test (toujours le même résultat pour le même nombre de lignes).
// Usage : generateur <nombre_de_lignes> <fichier_de_sortie.log>
#include <fstream>
#include <iostream>
#include <string>

/// État du générateur pseudo-aléatoire : toujours le même départ, donc toujours le même résultat.
static unsigned long long etat = 42;

// Nombre pseudo-aléatoire entre 0 et max - 1
/// Nombre pseudo-aléatoire entre 0 et max - 1.
static int alea(int max) {
    etat = etat * 6364136223846793005ULL + 1442695040888963407ULL;
    return static_cast<int>((etat >> 33) % static_cast<unsigned long long>(max));
}

/// Point d'entrée : `generateur <nombre_de_lignes> <fichier_de_sortie.log>`.
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage : generateur <nombre_de_lignes> <fichier.log>\n";
        return 1;
    }
    const long long n = std::stoll(argv[1]);
    std::ofstream sortie(argv[2]);
    if (!sortie) {
        std::cerr << "Impossible d'ecrire " << argv[2] << " (le dossier existe-t-il ?)\n";
        return 1;
    }

    const char* utilisateurs[] = {"alice", "bob",   "carol", "dave", "erin",
                                  "frank", "grace", "heidi", "ivan", "judy"};
    long long t = 1767225600;   // 01/01/2026 00:00:00 UTC

    for (long long i = 0; i < n; i++) {
        t += alea(4);
        int tirage = alea(100);
        std::string evenement = "LOGIN";
        std::string resultat = "SUCCESS";
        if (tirage >= 70 && tirage < 85) resultat = "FAIL";
        else if (tirage >= 85 && tirage < 95) evenement = "FILE_ACCESS";
        else if (tirage >= 95) evenement = "LOGOUT";

        sortie << t << ";10.0." << alea(5) << "." << (1 + alea(250)) << ";"
               << utilisateurs[alea(10)] << ";" << evenement << ";" << resultat << "\n";

        if (i % 5000 == 0) {    // une attaque toutes les 5000 lignes : 8 échecs en 8 secondes
            for (int k = 0; k < 8; k++) {
                sortie << (t + k) << ";203.0.113." << ((i / 5000) % 250)
                       << ";root;LOGIN;FAIL\n";
            }
        }
    }
    return 0;
}
