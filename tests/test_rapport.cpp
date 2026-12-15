// US-06 et US-07 : le rapport
#include <sstream>
#include "mini_test.h"
#include "rapport.h"

static bool contientTexte(const std::string& texte, const std::string& morceau) {
    return texte.find(morceau) != std::string::npos;
}

TEST(Rapport, ContientLesCompteurs) {
    EN_ATTENTE("US-06 : ecrireRapport pas encore ecrit. Supprimez cette ligne en commencant la story.");
    std::vector<Alerte> alertes;
    alertes.push_back(creerAlerte(3, "ListeNoire", "1.1.1.1", "msg", 1));
    alertes.push_back(creerAlerte(1, "HorsHoraires", "2.2.2.2", "msg", 2));
    std::ostringstream sortie;
    ecrireRapport(sortie, alertes, 100, 3, 1.5);
    std::string texte = sortie.str();
    EXPECT_TRUE(contientTexte(texte, "Lignes analysees : 100"));
    EXPECT_TRUE(contientTexte(texte, "Lignes rejetees : 3"));
    EXPECT_TRUE(contientTexte(texte, "Alertes : 2 (Critique=1, Elevee=0, Moyenne=1)"));
}

TEST(Rapport, DetailDeLaPremiereAlerte) {
    std::vector<Alerte> alertes;
    alertes.push_back(creerAlerte(3, "ListeNoire", "1.1.1.1", "bloquee", 42));
    std::ostringstream sortie;
    ecrireRapport(sortie, alertes, 1, 0, 0.0);
    EXPECT_TRUE(contientTexte(sortie.str(), "[CRITIQUE] t=42 ip=1.1.1.1 ListeNoire : bloquee"));
}

TEST(Rapport, SansAlerte) {
    EN_ATTENTE("US-06 : ecrireRapport pas encore ecrit. Supprimez cette ligne en commencant la story.");
    std::vector<Alerte> alertes;
    std::ostringstream sortie;
    ecrireRapport(sortie, alertes, 0, 0, 0.0);
    EXPECT_TRUE(contientTexte(sortie.str(), "Alertes : 0 (Critique=0, Elevee=0, Moyenne=0)"));
}

TEST(Rapport, LimiteLeDetailA20Alertes) {
    std::vector<Alerte> alertes;
    for (int i = 0; i < 30; i++) alertes.push_back(creerAlerte(1, "HorsHoraires", "1.1.1.1", "m", i));
    std::ostringstream sortie;
    ecrireRapport(sortie, alertes, 30, 0, 0.0);
    EXPECT_TRUE(contientTexte(sortie.str(), "... (10 alertes supplementaires)"));
}

TEST(Rapport, PasDeLigneSupplementaireA20Alertes) {
    std::vector<Alerte> alertes;
    for (int i = 0; i < 20; i++) alertes.push_back(creerAlerte(1, "HorsHoraires", "1.1.1.1", "m", i));
    std::ostringstream sortie;
    ecrireRapport(sortie, alertes, 20, 0, 0.0);
    EXPECT_FALSE(contientTexte(sortie.str(), "supplementaires"));
}
