/**
 * @file ecoute.h
 * @brief FOURNI : crée la socket d'écoute du serveur (socket, bind, listen) (US-14).
 */
#pragma once
#include <iostream>
#include "reseau.h"

/**
 * @brief Crée une socket qui écoute sur un port TCP.
 * @param port Le numéro de port, par exemple 5000.
 * @return La socket d'écoute, ou SOCKET_INVALIDE en cas d'erreur (message sur std::cerr).
 */
inline socket_t creer_ecoute(int port) {
    socket_t ecoute = socket(AF_INET, SOCK_STREAM, 0);
    if (ecoute == SOCKET_INVALIDE) { std::cerr << "socket() a echoue\n"; return SOCKET_INVALIDE; }
#ifndef _WIN32
    int oui = 1;   // evite "port deja utilise" juste apres l'arret du serveur
    setsockopt(ecoute, SOL_SOCKET, SO_REUSEADDR, &oui, sizeof(oui));
#endif
    sockaddr_in adr{};
    adr.sin_family      = AF_INET;
    adr.sin_addr.s_addr = htonl(INADDR_ANY);
    adr.sin_port        = htons(static_cast<unsigned short>(port));
    if (bind(ecoute, (sockaddr*)&adr, sizeof(adr)) < 0) {
        std::cerr << "bind() a echoue : port deja utilise ?\n";
        fermer(ecoute);
        return SOCKET_INVALIDE;
    }
    if (listen(ecoute, 5) < 0) { std::cerr << "listen() a echoue\n"; fermer(ecoute); return SOCKET_INVALIDE; }
    return ecoute;
}
