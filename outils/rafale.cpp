/**
 * @file rafale.cpp
 * @brief FOURNI : lance plusieurs clients en même temps, chacun envoie beaucoup de PING (US-14).
 *
 * Usage : `rafale [clients] [messages] [port]` (par défaut 4, 1000 et 5000).
 * À la fin, le programme demande STATS au serveur et compare avec le nombre attendu.
 * Il retourne 0 si les deux nombres sont égaux, 1 sinon (c'est ce qui arrive sans mutex).
 */
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include "reseau.h"

/// Se connecte au serveur local. Retourne SOCKET_INVALIDE en cas d'échec.
static socket_t connecter(int port) {
    socket_t s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in serveur{};
    serveur.sin_family = AF_INET;
    serveur.sin_port   = htons(static_cast<unsigned short>(port));
    inet_pton(AF_INET, "127.0.0.1", &serveur.sin_addr);
    if (connect(s, (sockaddr*)&serveur, sizeof(serveur)) < 0) return SOCKET_INVALIDE;
    return s;
}

/// Lit une ligne de la réponse du serveur. Retourne false si la connexion est fermée.
static bool lire(socket_t s, std::string& ligne) {
    ligne.clear();
    char c;
    while (recv(s, &c, 1, 0) == 1) {
        if (c == '\n') return true;
        if (c != '\r') ligne += c;
    }
    return false;
}

/// Point d'entrée de l'outil.
int main(int argc, char* argv[]) {
    int clients  = argc > 1 ? std::atoi(argv[1]) : 4;
    int messages = argc > 2 ? std::atoi(argv[2]) : 1000;
    int port     = argc > 3 ? std::atoi(argv[3]) : 5000;
    if (!reseau_init()) return 1;

    std::vector<std::thread> fils;
    for (int i = 0; i < clients; ++i) {
        fils.emplace_back([messages, port] {
            socket_t s = connecter(port);
            if (s == SOCKET_INVALIDE) { std::cerr << "connexion impossible\n"; return; }
            std::string ligne;
            lire(s, ligne);                                   // message d'accueil
            for (int m = 0; m < messages; ++m) {
                envoyer_ligne(s, "PING");
                lire(s, ligne);
            }
            envoyer_ligne(s, "QUIT");
            lire(s, ligne);
            fermer(s);
        });
    }
    for (auto& f : fils) f.join();

    socket_t s = connecter(port);
    if (s == SOCKET_INVALIDE) { std::cerr << "connexion impossible\n"; return 1; }
    std::string ligne;
    lire(s, ligne);
    envoyer_ligne(s, "STATS");
    lire(s, ligne);
    envoyer_ligne(s, "QUIT");
    fermer(s);

    // Chaque PING et chaque QUIT compte, plus la commande STATS elle-meme.
    long attendu = static_cast<long>(clients) * (messages + 1) + 1;
    const std::string attenduTexte = "STATS requetes=" + std::to_string(attendu);
    std::cout << "reponse du serveur : " << ligne << "\nattendu            : " << attenduTexte << std::endl;
    reseau_fin();
    return ligne == attenduTexte ? 0 : 1;
}
