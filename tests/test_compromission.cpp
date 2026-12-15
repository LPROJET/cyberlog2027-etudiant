// US-11 : une connexion réussie juste après une force brute (compte probablement compromis).
#include "detection.h"
#include "mini_test.h"
#include "outils_tests.h"

/// Cinq échecs de 10.0.0.1 aux secondes 0, 10, 20, 30, 40 : la force brute se termine à t = 40.
static std::vector<LogEntry> cinqEchecs() {
    return echecs({0, 10, 20, 30, 40});
}

TEST(Compromission, SuccesJusteApresLaForceBruteDonneUneAlerte) {
    std::vector<LogEntry> v = cinqEchecs();
    v.push_back(creer(45, "10.0.0.1", "root", "LOGIN", "SUCCESS"));
    std::vector<Alerte> a = detecterSuccesApresEchecs(v);
    ASSERT_EQ(1, nb(a));
    EXPECT_EQ(3, a[0].niveau);
    EXPECT_EQ("SuccesApresEchecs", a[0].regle);
    EXPECT_EQ("10.0.0.1", a[0].ip);
    EXPECT_EQ(45, a[0].horodatage);
}

TEST(Compromission, SuccesTropTardNeDonnePasDAlerte) {
    std::vector<LogEntry> v = cinqEchecs();
    v.push_back(creer(100, "10.0.0.1", "root", "LOGIN", "SUCCESS"));   // 60 s après t = 40
    EXPECT_EQ(0, nb(detecterSuccesApresEchecs(v)));
}

TEST(Compromission, SuccesA59SecondesDonneUneAlerte) {
    std::vector<LogEntry> v = cinqEchecs();
    v.push_back(creer(99, "10.0.0.1", "root", "LOGIN", "SUCCESS"));
    EXPECT_EQ(1, nb(detecterSuccesApresEchecs(v)));
}

TEST(Compromission, QuatreEchecsSeulementNeFontPasUneForceBrute) {
    std::vector<LogEntry> v = echecs({0, 10, 20, 30});
    v.push_back(creer(35, "10.0.0.1", "root", "LOGIN", "SUCCESS"));
    EXPECT_EQ(0, nb(detecterSuccesApresEchecs(v)));
}

TEST(Compromission, SuccesDUneAutreIpNeComptePas) {
    std::vector<LogEntry> v = cinqEchecs();
    v.push_back(creer(45, "10.0.0.2", "alice", "LOGIN", "SUCCESS"));
    EXPECT_EQ(0, nb(detecterSuccesApresEchecs(v)));
}

TEST(Compromission, SeuilEtFenetrePersonnalises) {
    std::vector<LogEntry> v = echecs({0, 1, 2});
    v.push_back(creer(10, "10.0.0.1", "root", "LOGIN", "SUCCESS"));
    EXPECT_EQ(0, nb(detecterSuccesApresEchecs(v)));          // seuil 5 : pas de force brute
    EXPECT_EQ(1, nb(detecterSuccesApresEchecs(v, 3, 30)));   // seuil 3, fenêtre 30 s
}

TEST(Compromission, UneSeuleAlerteParIp) {
    std::vector<LogEntry> v = cinqEchecs();
    v.push_back(creer(45, "10.0.0.1", "root", "LOGIN", "SUCCESS"));
    v.push_back(creer(50, "10.0.0.1", "root", "LOGIN", "SUCCESS"));
    EXPECT_EQ(1, nb(detecterSuccesApresEchecs(v)));
}

TEST(Compromission, AnalyserInclutLaNouvelleRegle) {
    EN_ATTENTE("US-11 : la regle doit etre appelee dans analyser(). Supprimez cette ligne en commencant l'integration.");
    const long long T = 1767254400;   // 8 h UTC : pas d'alerte « hors horaires »
    std::vector<LogEntry> v = echecs({T, T + 10, T + 20, T + 30, T + 40});
    v.push_back(creer(T + 45, "10.0.0.1", "root", "LOGIN", "SUCCESS"));
    std::vector<Alerte> a = analyser(v, std::vector<std::string>());
    ASSERT_EQ(2, nb(a));
    EXPECT_EQ("SuccesApresEchecs", a[0].regle);   // niveau 3 avant le niveau 2
    EXPECT_EQ("ForceBrute", a[1].regle);
}
