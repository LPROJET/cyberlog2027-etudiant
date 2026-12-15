// US-13 : les 4 règles dans 4 threads donnent le même résultat qu'en séquentiel.
#include <fstream>
#include "mini_test.h"
#include "outils_tests.h"
#include "parallele.h"

static std::string signature(const std::vector<Alerte>& alertes) {
    std::string s;
    for (std::size_t i = 0; i < alertes.size(); i++) {
        s += std::to_string(alertes[i].niveau) + "|" + alertes[i].ip + "|" +
             std::to_string(alertes[i].horodatage) + "|" + alertes[i].message + "\n";
    }
    return s;
}

TEST(Parallele, MemeResultatQueLaVersionSequentielleSurLeFichierExemple) {
    EN_ATTENTE("US-13 : ce test a besoin de US-01 a US-06 et de US-11 deja fusionnees dans main. Supprimez cette ligne quand c'est le cas.");
    std::ifstream fichier(std::string(DATA_DIR) + "/exemple.log");
    int rejetees = 0;
    std::vector<LogEntry> entrees = lireFlux(fichier, rejetees);
    std::vector<std::string> listeNoire(1, "203.0.113.66");

    std::vector<Alerte> enParallele = analyserEnParallele(entrees, listeNoire);
    ASSERT_EQ(4, nb(enParallele));
    EXPECT_TRUE(signature(enParallele) == signature(analyser(entrees, listeNoire)));
}

TEST(Parallele, MemeResultatSurUnGrosJournal) {
    std::vector<LogEntry> v;
    for (int i = 0; i < 20000; i++) {
        v.push_back(creer(1767225600LL + i, "10.0." + std::to_string(i % 40) + ".1", "u", "LOGIN",
                          (i % 3 == 0) ? "FAIL" : "SUCCESS"));
    }
    std::vector<std::string> listeNoire(1, "10.0.7.1");
    EXPECT_TRUE(signature(analyserEnParallele(v, listeNoire)) == signature(analyser(v, listeNoire)));
}

TEST(Parallele, JournalVide) {
    std::vector<LogEntry> v;
    EXPECT_EQ(0, nb(analyserEnParallele(v, std::vector<std::string>())));
}
