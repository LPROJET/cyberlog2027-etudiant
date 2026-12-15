// US-01 et US-02 : lecture du journal
#include <fstream>
#include <sstream>
#include "journal.h"
#include "mini_test.h"

TEST(Journal, LigneValide) {
    LogEntry e;
    EXPECT_TRUE(lireLigne("1767225600;192.168.1.10;alice;LOGIN;FAIL", e));
    EXPECT_EQ(1767225600LL, e.horodatage);
    EXPECT_EQ("192.168.1.10", e.ip);
    EXPECT_EQ("alice", e.utilisateur);
    EXPECT_EQ("LOGIN", e.evenement);
    EXPECT_EQ("FAIL", e.resultat);
}

TEST(Journal, TropPeuDeChamps) {
    LogEntry e;
    EXPECT_FALSE(lireLigne("1767225600;192.168.1.10;alice", e));
}

TEST(Journal, TropDeChamps) {
    LogEntry e;
    EXPECT_FALSE(lireLigne("1;1.1.1.1;a;LOGIN;FAIL;en_trop", e));
}

TEST(Journal, HorodatageNonNumerique) {
    LogEntry e;
    EXPECT_FALSE(lireLigne("abc;1.1.1.1;a;LOGIN;FAIL", e));
}

TEST(Journal, HorodatagePartiellementNumerique) {
    LogEntry e;
    EXPECT_FALSE(lireLigne("12abc;1.1.1.1;a;LOGIN;FAIL", e));
}

TEST(Journal, EvenementInconnu) {
    LogEntry e;
    EXPECT_FALSE(lireLigne("1;1.1.1.1;a;HACK;FAIL", e));
}

TEST(Journal, ResultatInconnu) {
    LogEntry e;
    EXPECT_FALSE(lireLigne("1;1.1.1.1;a;LOGIN;PEUT_ETRE", e));
}

TEST(Journal, IpVide) {
    LogEntry e;
    EXPECT_FALSE(lireLigne("1;;a;LOGIN;FAIL", e));
}

TEST(Journal, FinDeLigneWindows) {
    LogEntry e;
    EXPECT_TRUE(lireLigne("1767225600;1.1.1.1;a;LOGIN;FAIL\r", e));
    EXPECT_EQ("FAIL", e.resultat);
}

TEST(Journal, FluxAvecUneLigneInvalide) {
    std::istringstream flux("1;1.1.1.1;a;LOGIN;FAIL\nn'importe quoi\n2;1.1.1.1;a;LOGIN;FAIL\n");
    int rejetees = 99;
    std::vector<LogEntry> entrees = lireFlux(flux, rejetees);
    EXPECT_EQ(2, static_cast<int>(entrees.size()));
    EXPECT_EQ(1, rejetees);
}

TEST(Journal, FluxVide) {
    std::istringstream flux("");
    int rejetees = 99;
    std::vector<LogEntry> entrees = lireFlux(flux, rejetees);
    EXPECT_EQ(0, static_cast<int>(entrees.size()));
    EXPECT_EQ(0, rejetees);
}

TEST(Journal, LignesVidesEtFinsDeLigneWindows) {
    std::istringstream flux("1;1.1.1.1;a;LOGIN;FAIL\r\n\r\n2;1.1.1.1;a;LOGOUT;SUCCESS\r\n");
    int rejetees = 99;
    std::vector<LogEntry> entrees = lireFlux(flux, rejetees);
    EXPECT_EQ(2, static_cast<int>(entrees.size()));
    EXPECT_EQ(0, rejetees);
}

TEST(Journal, FichierExemple) {
    std::ifstream fichier(std::string(DATA_DIR) + "/exemple.log");
    EXPECT_TRUE(fichier.is_open());
    int rejetees = 0;
    std::vector<LogEntry> entrees = lireFlux(fichier, rejetees);
    EXPECT_EQ(10, static_cast<int>(entrees.size()));
    EXPECT_EQ(1, rejetees);
}
