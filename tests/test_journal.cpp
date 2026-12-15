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
    // TODO : écrire ce test. Scénario : trop Peu De Champs.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(Journal, TropDeChamps) {
    // TODO : écrire ce test. Scénario : trop De Champs.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(Journal, HorodatageNonNumerique) {
    // TODO : écrire ce test. Scénario : horodatage Non Numerique.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(Journal, HorodatagePartiellementNumerique) {
    // TODO : écrire ce test. Scénario : horodatage Partiellement Numerique.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(Journal, EvenementInconnu) {
    // TODO : écrire ce test. Scénario : evenement Inconnu.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(Journal, ResultatInconnu) {
    // TODO : écrire ce test. Scénario : resultat Inconnu.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(Journal, IpVide) {
    // TODO : écrire ce test. Scénario : ip Vide.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(Journal, FinDeLigneWindows) {
    // TODO : écrire ce test. Scénario : fin De Ligne Windows.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(Journal, FluxAvecUneLigneInvalide) {
    // TODO : écrire ce test. Scénario : flux Avec Une Ligne Invalide.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(Journal, FluxVide) {
    std::istringstream flux("");
    int rejetees = 99;
    std::vector<LogEntry> entrees = lireFlux(flux, rejetees);
    EXPECT_EQ(0, static_cast<int>(entrees.size()));
    EXPECT_EQ(0, rejetees);
}

TEST(Journal, LignesVidesEtFinsDeLigneWindows) {
    // TODO : écrire ce test. Scénario : lignes Vides Et Fins De Ligne Windows.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(Journal, FichierExemple) {
    // TODO : écrire ce test. Scénario : fichier Exemple.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}
