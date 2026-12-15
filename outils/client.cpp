/**
 * @file client.cpp
 * @brief FOURNI : client interactif pour essayer le serveur à la main (US-14).
 *
 * Usage : `client [adresse] [port]` (par défaut 127.0.0.1 et 5000).
 * Chaque ligne tapée est envoyée au serveur ; tout ce que le serveur répond est affiché.
 */
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>
#include "reseau.h"

/// Point d'entrée du client.
int main(int argc, char* argv[]) {
    const char* adresse = argc > 1 ? argv[1] : "127.0.0.1";
    int port = argc > 2 ? std::atoi(argv[2]) : 5000;
    if (!reseau_init()) { std::cerr << "Winsock indisponible\n"; return 1; }

    socket_t s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serveur{};
    serveur.sin_family = AF_INET;
    serveur.sin_port   = htons(static_cast<unsigned short>(port));
    if (inet_pton(AF_INET, adresse, &serveur.sin_addr) != 1) { std::cerr << "adresse invalide\n"; return 1; }
    if (connect(s, (sockaddr*)&serveur, sizeof(serveur)) < 0) {
        std::cerr << "connexion impossible : serveur lance ? bon port ?\n";
        return 1;
    }
    std::cout << "[connecte a " << adresse << ":" << port << "]" << std::endl;

    // Un thread affiche tout ce qui arrive, pendant que le thread principal envoie.
    std::thread lecteur([s] {
        char tampon[256];
        int n;
        while ((n = recv(s, tampon, sizeof(tampon), 0)) > 0) {
            std::fwrite(tampon, 1, static_cast<size_t>(n), stdout);
            std::fflush(stdout);
        }
        std::printf("[connexion fermee]\n");
        std::fflush(stdout);
        std::_Exit(0);
    });

    std::string ligne;
    while (std::getline(std::cin, ligne)) envoyer_ligne(s, ligne);
    fermer_ecriture(s);   // plus rien a envoyer : le serveur verra recv() renvoyer 0
    lecteur.join();
    return 0;
}
