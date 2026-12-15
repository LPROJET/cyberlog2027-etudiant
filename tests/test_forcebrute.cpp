// US-03 : force brute, version simple (US-03)
#include "detection.h"
#include "mini_test.h"
#include "outils_tests.h"

// ----- Force brute (US-03) : seuil 5, fenêtre 60 s -----

TEST(ForceBrute, CinqEchecsEn40Secondes) {
    EN_ATTENTE("US-03 : detecterForceBruteSimple pas encore ecrit. Supprimez cette ligne en commencant la story.");
    std::vector<Alerte> a = detecterForceBruteSimple(echecs({0, 10, 20, 30, 40}));
    ASSERT_EQ(1, nb(a));
    EXPECT_EQ(2, a[0].niveau);
    EXPECT_EQ("10.0.0.1", a[0].ip);
    EXPECT_EQ(0LL, a[0].horodatage);
}

TEST(ForceBrute, QuatreEchecsNeSuffisentPas) {
    EXPECT_EQ(0, nb(detecterForceBruteSimple(echecs({0, 10, 20, 30}))));
}

TEST(ForceBrute, EchecsTropEspaces) {
    // TODO : écrire ce test. Scénario : echecs Trop Espaces.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(ForceBrute, LimiteA59Secondes) {
    // TODO : écrire ce test. Scénario : limite A59 Secondes.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(ForceBrute, LimiteA60SecondesExclue) {
    // TODO : écrire ce test. Scénario : limite A60 Secondes Exclue.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(ForceBrute, DeuxIpMelangeesSousLeSeuil) {
    // TODO : écrire ce test. Scénario : deux Ip Melangees Sous Le Seuil.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(ForceBrute, DeuxIpAttaquantes) {
    // TODO : écrire ce test. Scénario : deux Ip Attaquantes.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(ForceBrute, LesSuccesNeComptentPas) {
    // TODO : écrire ce test. Scénario : les Succes Ne Comptent Pas.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(ForceBrute, JournalDansLeDesordre) {
    // TODO : écrire ce test. Scénario : journal Dans Le Desordre.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(ForceBrute, UneSeuleAlerteParIp) {
    // TODO : écrire ce test. Scénario : une Seule Alerte Par Ip.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}
