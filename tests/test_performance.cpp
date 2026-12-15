// ATTENTION : tant que detecterForceBrute appelle la version simple, le 2e test est très lent (environ 80 s en Release).
// Pour lancer seulement le premier :  tests_unitaires Performance.VersionRapideIdentique
// US-09 : la version rapide donne le même résultat que la version simple,
// et reste rapide.
#include <set>
#include "chrono_simple.h"
#include "detection.h"
#include "mini_test.h"
#include "outils_tests.h"

static void ajouterEchecs(std::vector<LogEntry>& v, const std::string& ip, long long debut,
                          const std::vector<long long>& decalages) {
    for (std::size_t i = 0; i < decalages.size(); i++) {
        v.push_back(creer(debut + decalages[i], ip, "root", "LOGIN", "FAIL"));
    }
}

// Journal reproductible : du bruit, des attaques (6 échecs en 5 s), des quasi-attaques
// (4 échecs) et des cas limites (dernier échec à 59 s : alerte ; à 60 s : pas d'alerte).
static std::vector<LogEntry> fabriquer(int n) {
    std::vector<LogEntry> v;
    for (int i = 0; i < n; i++) {
        long long t = 1767225600LL + i / 2;
        std::string ip = "10.0." + std::to_string(i % 50) + "." + std::to_string(i % 250);
        v.push_back(creer(t, ip, "u", "LOGIN", (i % 3 == 0) ? "FAIL" : "SUCCESS"));

        if (i % 1000 == 0)
            ajouterEchecs(v, "203.0.113." + std::to_string((i / 1000) % 250), t, {0, 1, 2, 3, 4, 5});
        if (i % 1000 == 400)
            ajouterEchecs(v, "198.51.100." + std::to_string((i / 1000) % 250), t, {0, 1, 2, 3});
        if (i % 2000 == 700)
            ajouterEchecs(v, "192.0.2." + std::to_string((i / 2000) % 250), t, {0, 15, 30, 45, 59});
        if (i % 2000 == 1700)
            ajouterEchecs(v, "192.0.3." + std::to_string((i / 2000) % 250), t, {0, 15, 30, 45, 60});
    }
    return v;
}

// Une alerte = une chaîne unique (IP + horodatage + message) pour comparer deux résultats.
static std::set<std::string> empreintes(const std::vector<Alerte>& alertes) {
    std::set<std::string> s;
    for (std::size_t i = 0; i < alertes.size(); i++) {
        s.insert(alertes[i].ip + "@" + std::to_string(alertes[i].horodatage) + "@" + alertes[i].message);
    }
    return s;
}

TEST(Performance, VersionRapideIdentiqueALaVersionSimple) {
    EN_ATTENTE("US-09 : la version rapide de la force brute pas encore ecrit. Supprimez cette ligne en commencant la story.");
    std::vector<LogEntry> v = fabriquer(10000);
    std::vector<Alerte> simple = detecterForceBruteSimple(v);
    std::vector<Alerte> rapide = detecterForceBrute(v);
    EXPECT_TRUE(empreintes(simple) == empreintes(rapide));
    EXPECT_EQ(15, static_cast<int>(rapide.size()));   // 10 attaques + 5 cas limites à 59 s
}

TEST(Performance, VersionRapideSur200000LignesEnMoinsDe2Secondes) {
    EN_ATTENTE("US-09 : la version rapide de la force brute pas encore ecrit. Supprimez cette ligne en commencant la story.");
    std::vector<LogEntry> v = fabriquer(200000);
    Chrono chrono;
    std::vector<Alerte> a = detecterForceBrute(v);
    double ms = chrono.millisecondes();
    EXPECT_TRUE(ms < 2000.0);
    EXPECT_EQ(300, static_cast<int>(a.size()));       // 200 attaques + 100 cas limites
}
