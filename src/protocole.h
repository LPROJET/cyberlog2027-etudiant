/**
 * @file protocole.h
 * @brief Le protocole texte du serveur CyberLog (US-14).
 *
 * Le client envoie une ligne de texte, le serveur répond par une ligne :
 *
 * | Commande           | Réponse                              |
 * |--------------------|--------------------------------------|
 * | `PING`             | `PONG`                               |
 * | `LOG <ligne>`      | `OK` si la ligne est valide, sinon `REJET` |
 * | `STATS`            | `STATS requetes=N`                   |
 * | `QUIT`             | `BYE`, puis le serveur ferme la connexion |
 * | autre chose        | `ERREUR commande inconnue`           |
 *
 * Toutes les requêtes sont comptées, y compris `STATS` et `QUIT`.
 */
#pragma once
#include <string>
#include "journal.h"

/**
 * @brief Calcule la réponse à une ligne reçue, sans aucun accès au réseau.
 *
 * Comme cette fonction ne touche pas aux sockets, on peut la tester sans réseau.
 * @tparam Compteur Un type qui a ajouter(int) et valeur() : CompteurProtege ou CompteurNonProtege.
 * @param ligne La ligne reçue, sans le '\n' final.
 * @param[out] fin Passe à true quand le client demande QUIT.
 * @param[in,out] requetes Le compteur partagé de requêtes (un seul pour tous les clients).
 * @return La réponse à envoyer, sans le '\n' final.
 */
template <class Compteur>
std::string repondre(const std::string& ligne, bool& fin, Compteur& requetes) {
    requetes.ajouter(1);
    if (ligne == "PING") return "PONG";
    if (ligne == "QUIT") {
        fin = true;
        return "BYE";
    }
    if (ligne == "STATS") return "STATS requetes=" + std::to_string(requetes.valeur());
    if (ligne.compare(0, 4, "LOG ") == 0) {
        LogEntry entree;
        if (lireLigne(ligne.substr(4), entree)) return "OK";
        return "REJET";
    }
    return "ERREUR commande inconnue";
}
