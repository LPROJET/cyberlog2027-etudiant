// Premiers tests : ils passent dès le départ. Ils servent à vérifier que la chaîne
// (compilation + tests + intégration continue) fonctionne avant d'écrire du code.
#include "detection.h"
#include "journal.h"
#include "mini_test.h"

TEST(Demo, HeureUtcDeMinuit) {
    EXPECT_EQ(0, heureUtc(1767225600));   // 01/01/2026 00:00:00 UTC
}

TEST(Demo, HeureUtcDeHuitHeures) {
    EXPECT_EQ(8, heureUtc(1767254400));
}

TEST(Demo, DecouperUneLigne) {
    std::vector<std::string> champs = decouper("a;b;c", ';');
    EXPECT_EQ(3, static_cast<int>(champs.size()));
    EXPECT_EQ("b", champs[1]);
}

TEST(Demo, NomsDesNiveaux) {
    EXPECT_EQ("CRITIQUE", nomNiveau(3));
    EXPECT_EQ("ELEVEE", nomNiveau(2));
    EXPECT_EQ("MOYENNE", nomNiveau(1));
}
