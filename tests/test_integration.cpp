// Test d'intégration (journal + détection + tri) sur un vrai fichier
#include <fstream>
#include "detection.h"
#include "journal.h"
#include "mini_test.h"

TEST(Integration, FichierExemple) {
    EN_ATTENTE("US-06 : analyser, apres US-01 a US-05 pas encore ecrit. Supprimez cette ligne en commencant la story.");
    std::ifstream fichier(std::string(DATA_DIR) + "/exemple.log");
    EXPECT_TRUE(fichier.is_open());
    int rejetees = 0;
    std::vector<LogEntry> entrees = lireFlux(fichier, rejetees);

    std::vector<std::string> listeNoire;
    listeNoire.push_back("203.0.113.66");
    std::vector<Alerte> alertes = analyser(entrees, listeNoire);

    // 203.0.113.7 : force brute (niveau 2) puis connexion réussie 7 s après (niveau 3, US-11)
    ASSERT_EQ(4, static_cast<int>(alertes.size()));
    EXPECT_EQ(3, alertes[0].niveau);
    EXPECT_EQ("SuccesApresEchecs", alertes[0].regle);
    EXPECT_EQ("203.0.113.7", alertes[0].ip);
    EXPECT_EQ(3, alertes[1].niveau);
    EXPECT_EQ("203.0.113.66", alertes[1].ip);
    EXPECT_EQ(2, alertes[2].niveau);
    EXPECT_EQ("203.0.113.7", alertes[2].ip);
    EXPECT_EQ(1, alertes[3].niveau);
    EXPECT_EQ("10.0.0.5", alertes[3].ip);
}

TEST(Integration, FichierAvecFinsDeLigneWindows) {
    EN_ATTENTE("US-01 et US-02 : lireFlux et lireLigne pas encore ecrit. Supprimez cette ligne en commencant la story.");
    std::ifstream fichier(std::string(DATA_DIR) + "/crlf.log", std::ios::binary);
    EXPECT_TRUE(fichier.is_open());
    int rejetees = 0;
    std::vector<LogEntry> entrees = lireFlux(fichier, rejetees);
    EXPECT_EQ(10, static_cast<int>(entrees.size()));
    EXPECT_EQ(1, rejetees);
}

TEST(Integration, FichierVide) {
    std::ifstream fichier(std::string(DATA_DIR) + "/vide.log");
    EXPECT_TRUE(fichier.is_open());
    int rejetees = 0;
    std::vector<LogEntry> entrees = lireFlux(fichier, rejetees);
    EXPECT_EQ(0, static_cast<int>(entrees.size()));
    EXPECT_EQ(0, rejetees);
}
