/**
 * @file serveur.cpp
 * @brief US-14 : serveur TCP qui reçoit des lignes de journal, un thread par client.
 *
 * Usage : `serveur [port] [places]` (par défaut le port 5000 et 4 clients à la fois).
 *
 * - Un thread sert chaque client.
 * - Un sémaphore limite le nombre de clients servis en même temps.
 * - Un compteur partagé compte toutes les requêtes : il est protégé par un mutex,
 *   sauf dans le programme `serveur_sans_mutex` (même code, compilé avec SANS_MUTEX).
 */
#include <cstdlib>
#include <iostream>
#include <mutex>
#include <string>
#include <functional>
#include <thread>
#include "compteur.h"
#include "ecoute.h"
#include "protocole.h"
#include "reseau.h"
#include "semaphore.h"

#ifdef SANS_MUTEX
using CompteurServeur = CompteurNonProtege;   // data race voulue : pour l'expérience
#else
using CompteurServeur = CompteurProtege;      // protégé par un mutex
#endif

static CompteurServeur requetes;   ///< Toutes les requêtes de tous les clients.
static std::mutex mutexConsole;    ///< Une seule ligne affichée à la fois.

/// Affiche un message sans qu'il se mélange avec ceux des autres threads.
static void afficher(const std::string& message) {
    std::lock_guard<std::mutex> verrou(mutexConsole);
    std::cout << message << std::endl;
}

/**
 * @brief Lit une ligne envoyée par le client.
 * @param s La socket du client.
 * @param[out] ligne La ligne reçue, sans '\n' ni '\r'.
 * @return false si le client a fermé la connexion.
 */
static bool lireLigneReseau(socket_t s, std::string& ligne) {
    ligne.clear();
    char c;
    while (true) {
        int n = recv(s, &c, 1, 0);
        if (n <= 0) return false;
        if (c == '\n') break;
        if (c != '\r') ligne += c;
    }
    return true;
}

/**
 * @brief Sert un client jusqu'à son départ (dans son propre thread).
 * @param client La socket du client.
 * @param id Le numéro du client, pour les messages.
 * @param places Le sémaphore qui limite les clients servis en même temps.
 */
static void servirClient(socket_t client, int id, Semaphore& places) {
    const std::string nom = "client " + std::to_string(id);
    afficher(nom + " en attente d'une place");
    places.acquerir();                       // attend qu'une place soit libre
    afficher(nom + " servi");

    envoyer_ligne(client, "CYBERLOG pret");
    std::string ligne;
    bool fin = false;
    while (!fin && lireLigneReseau(client, ligne)) {
        envoyer_ligne(client, repondre(ligne, fin, requetes));
    }
    fermer(client);

    places.liberer();                        // rend la place
    afficher(nom + " parti");
}

/// Point d'entrée : accepte les clients et lance un thread par client.
int main(int argc, char* argv[]) {
    const int port = argc > 1 ? std::atoi(argv[1]) : 5000;
    const int nbPlaces = argc > 2 ? std::atoi(argv[2]) : 4;
    if (port < 1 || port > 65535 || nbPlaces < 1) {
        std::cerr << "Usage : serveur [port] [places]\n";
        return 1;
    }
    if (!reseau_init()) { std::cerr << "Winsock indisponible\n"; return 1; }

    socket_t ecoute = creer_ecoute(port);
    if (ecoute == SOCKET_INVALIDE) return 1;
#ifdef SANS_MUTEX
    afficher("serveur SANS MUTEX en ecoute sur le port " + std::to_string(port));
#else
    afficher("serveur en ecoute sur le port " + std::to_string(port) + " (" +
             std::to_string(nbPlaces) + " clients a la fois)");
#endif

    static Semaphore places(nbPlaces);       // static : partagé par tous les threads
    int id = 0;
    while (true) {
        socket_t client = accept(ecoute, nullptr, nullptr);
        if (client == SOCKET_INVALIDE) continue;
        ++id;
        std::thread(servirClient, client, id, std::ref(places)).detach();
    }
}
