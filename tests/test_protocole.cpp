// US-14 : le protocole du serveur se teste sans aucun réseau.
#include <thread>
#include <vector>
#include "compteur.h"
#include "mini_test.h"
#include "protocole.h"

TEST(Protocole, PingRepondPong) {
    CompteurProtege c;
    bool fin = false;
    EXPECT_EQ("PONG", repondre("PING", fin, c));
    EXPECT_FALSE(fin);
}

TEST(Protocole, LogValideRepondOk) {
    CompteurProtege c;
    bool fin = false;
    EXPECT_EQ("OK", repondre("LOG 1767254405;10.0.0.1;root;LOGIN;FAIL", fin, c));
}

TEST(Protocole, LogInvalideRepondErreur) {
    CompteurProtege c;
    bool fin = false;
    EXPECT_EQ("REJET", repondre("LOG n'importe quoi", fin, c));
}

TEST(Protocole, CommandeInconnue) {
    CompteurProtege c;
    bool fin = false;
    EXPECT_EQ("ERREUR commande inconnue", repondre("HELLO", fin, c));
}

TEST(Protocole, QuitTermineLaConversation) {
    CompteurProtege c;
    bool fin = false;
    EXPECT_EQ("BYE", repondre("QUIT", fin, c));
    EXPECT_TRUE(fin);
}

TEST(Protocole, StatsCompteToutesLesRequetesYComprisStats) {
    CompteurProtege c;
    bool fin = false;
    repondre("PING", fin, c);
    repondre("PING", fin, c);
    repondre("HELLO", fin, c);
    EXPECT_EQ("STATS requetes=4", repondre("STATS", fin, c));
}

TEST(Protocole, LeCompteurProtegeResisteAuxThreads) {
    CompteurProtege c;
    std::vector<std::thread> clients;
    for (int i = 0; i < 4; i++) {
        clients.push_back(std::thread([&c] {
            bool fin = false;
            for (int k = 0; k < 5000; k++) repondre("PING", fin, c);
        }));
    }
    for (std::size_t i = 0; i < clients.size(); i++) clients[i].join();
    bool fin = false;
    EXPECT_EQ("STATS requetes=20001", repondre("STATS", fin, c));
}
