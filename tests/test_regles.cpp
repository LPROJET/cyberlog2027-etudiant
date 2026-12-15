// US-04, US-05 et US-06 : liste noire, hors horaires, assemblage et tri
#include "detection.h"
#include "mini_test.h"
#include "outils_tests.h"

// ----- Liste noire (US-04) -----

TEST(ListeNoire, UneAlerteMemeSiVueTroisFois) {
    EN_ATTENTE("US-04 : detecterListeNoire pas encore ecrit. Supprimez cette ligne en commencant la story.");
    std::vector<std::string> liste;
    liste.push_back("203.0.113.66");
    std::vector<LogEntry> v;
    for (long long t = 0; t < 3; t++) v.push_back(creer(t, "203.0.113.66", "guest", "FILE_ACCESS", "SUCCESS"));
    std::vector<Alerte> a = detecterListeNoire(v, liste);
    ASSERT_EQ(1, nb(a));
    EXPECT_EQ(3, a[0].niveau);
}

TEST(ListeNoire, IpNonListee) {
    std::vector<std::string> liste;
    liste.push_back("203.0.113.66");
    std::vector<LogEntry> v;
    v.push_back(creer(0, "10.0.0.1", "alice", "LOGIN", "SUCCESS"));
    EXPECT_EQ(0, nb(detecterListeNoire(v, liste)));
}

TEST(ListeNoire, ListeVide) {
    std::vector<std::string> liste;
    std::vector<LogEntry> v;
    v.push_back(creer(0, "10.0.0.1", "alice", "LOGIN", "SUCCESS"));
    EXPECT_EQ(0, nb(detecterListeNoire(v, liste)));
}

// ----- Hors horaires (US-05) : plage autorisée 7 h - 20 h UTC -----

static int alertesHoraires(long long t, const std::string& resultat = "SUCCESS",
                           const std::string& evenement = "LOGIN") {
    std::vector<LogEntry> v;
    v.push_back(creer(t, "10.0.0.5", "bob", evenement, resultat));
    return nb(detecterHorsHoraires(v));
}

TEST(HorsHoraires, AlerteA3h) {
    EN_ATTENTE("US-05 : detecterHorsHoraires pas encore ecrit. Supprimez cette ligne en commencant la story.");
    EXPECT_EQ(1, alertesHoraires(1767236400));
}

TEST(HorsHoraires, PasDAlerteA7hPile) {
    EXPECT_EQ(0, alertesHoraires(1767250800));
}

TEST(HorsHoraires, PasDAlerteA8h) {
    // TODO : écrire ce test. Scénario : pas DAlerte A8h.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(HorsHoraires, PasDAlerteA19h59m59) {
    // TODO : écrire ce test. Scénario : pas DAlerte A19h59m59.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(HorsHoraires, AlerteA20hPile) {
    // TODO : écrire ce test. Scénario : alerte A20h Pile.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(HorsHoraires, UnEchecNeDeclenchePas) {
    // TODO : écrire ce test. Scénario : un Echec Ne Declenche Pas.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

TEST(HorsHoraires, UneDeconnexionNeDeclenchePas) {
    // TODO : écrire ce test. Scénario : une Deconnexion Ne Declenche Pas.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}

// ----- Assemblage et tri (US-06) -----

TEST(Analyser, TriParNiveauDecroissant) {
    EN_ATTENTE("US-06 : analyser, apres US-03 a US-05 pas encore ecrit. Supprimez cette ligne en commencant la story.");
    std::vector<LogEntry> v = echecs({1767254400, 1767254410, 1767254420, 1767254430, 1767254440}, "10.0.0.9");
    v.push_back(creer(1767255400, "203.0.113.66", "guest", "FILE_ACCESS", "SUCCESS"));
    v.push_back(creer(1767236400, "10.0.0.5", "bob", "LOGIN", "SUCCESS"));
    std::vector<std::string> liste;
    liste.push_back("203.0.113.66");

    std::vector<Alerte> a = analyser(v, liste);
    ASSERT_EQ(3, nb(a));
    EXPECT_EQ(3, a[0].niveau);   // liste noire d'abord
    EXPECT_EQ(2, a[1].niveau);   // puis force brute
    EXPECT_EQ(1, a[2].niveau);   // puis hors horaires
}

TEST(Analyser, JournalVide) {
    // TODO : écrire ce test. Scénario : journal Vide.
    // Aidez-vous des tests déjà écrits ci-dessus et de docs/stories/.
    A_COMPLETER();
}
