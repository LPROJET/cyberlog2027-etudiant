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
    EXPECT_EQ(0, nb(detecterForceBruteSimple(echecs({0, 20, 40, 60, 80}))));
}

TEST(ForceBrute, LimiteA59Secondes) {
    EXPECT_EQ(1, nb(detecterForceBruteSimple(echecs({0, 15, 30, 45, 59}))));
}

TEST(ForceBrute, LimiteA60SecondesExclue) {
    EXPECT_EQ(0, nb(detecterForceBruteSimple(echecs({0, 15, 30, 45, 60}))));
}

TEST(ForceBrute, DeuxIpMelangeesSousLeSeuil) {
    std::vector<LogEntry> v;
    for (long long t = 0; t < 15; t += 5) {
        v.push_back(echec(t, "A"));
        v.push_back(echec(t + 1, "B"));
    }
    EXPECT_EQ(0, nb(detecterForceBruteSimple(v)));
}

TEST(ForceBrute, DeuxIpAttaquantes) {
    std::vector<LogEntry> v = echecs({0, 1, 2, 3, 4}, "A");
    std::vector<LogEntry> b = echecs({0, 1, 2, 3, 4}, "B");
    v.insert(v.end(), b.begin(), b.end());
    EXPECT_EQ(2, nb(detecterForceBruteSimple(v)));
}

TEST(ForceBrute, LesSuccesNeComptentPas) {
    std::vector<LogEntry> v;
    for (long long t = 0; t < 5; t++) v.push_back(creer(t, "10.0.0.1", "root", "LOGIN", "SUCCESS"));
    EXPECT_EQ(0, nb(detecterForceBruteSimple(v)));
}

TEST(ForceBrute, JournalDansLeDesordre) {
    std::vector<Alerte> a = detecterForceBruteSimple(echecs({40, 0, 30, 10, 20}));
    ASSERT_EQ(1, nb(a));
    EXPECT_EQ(0LL, a[0].horodatage);
}

TEST(ForceBrute, UneSeuleAlerteParIp) {
    EXPECT_EQ(1, nb(detecterForceBruteSimple(echecs({0, 1, 2, 3, 4, 5, 6, 7, 8, 9}))));
}
