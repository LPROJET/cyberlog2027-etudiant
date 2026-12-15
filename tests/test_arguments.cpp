// US-12 (bonus) : les options de la ligne de commande.
#include "arguments.h"
#include "mini_test.h"

/// Lit une ligne de commande écrite comme une liste de mots.
static bool lire(const std::vector<const char*>& mots, Options& o, std::string& erreur) {
    return lireArguments(static_cast<int>(mots.size()), mots.data(), o, erreur);
}

TEST(Arguments, SeulLeFichier) {
    EN_ATTENTE("US-12 : les options de la ligne de commande pas encore ecrit. Supprimez cette ligne en commencant la story.");
    Options o;
    std::string erreur;
    EXPECT_TRUE(lire({"cyberlog", "data/exemple.log"}, o, erreur));
    EXPECT_EQ("data/exemple.log", o.fichier);
    EXPECT_EQ("", o.rapport);
    EXPECT_EQ(5, o.seuil);
    EXPECT_EQ(60, o.fenetre);
    EXPECT_FALSE(o.parallele);
}

TEST(Arguments, FichierEtRapport) {
    EN_ATTENTE("US-12 : les options de la ligne de commande pas encore ecrit. Supprimez cette ligne en commencant la story.");
    Options o;
    std::string erreur;
    EXPECT_TRUE(lire({"cyberlog", "a.log", "r.txt"}, o, erreur));
    EXPECT_EQ("r.txt", o.rapport);
}

TEST(Arguments, TousLesOptions) {
    EN_ATTENTE("US-12 : les options de la ligne de commande pas encore ecrit. Supprimez cette ligne en commencant la story.");
    Options o;
    std::string erreur;
    EXPECT_TRUE(lire({"cyberlog", "--seuil", "3", "a.log", "--fenetre", "30", "--parallele"}, o, erreur));
    EXPECT_EQ(3, o.seuil);
    EXPECT_EQ(30, o.fenetre);
    EXPECT_TRUE(o.parallele);
    EXPECT_EQ("a.log", o.fichier);
}

TEST(Arguments, FichierManquant) {
    Options o;
    std::string erreur;
    EXPECT_FALSE(lire({"cyberlog"}, o, erreur));
    EXPECT_FALSE(erreur.empty());
}

TEST(Arguments, OptionInconnue) {
    Options o;
    std::string erreur;
    EXPECT_FALSE(lire({"cyberlog", "a.log", "--vite"}, o, erreur));
}

TEST(Arguments, SeuilSansValeurOuInvalide) {
    Options o;
    std::string erreur;
    EXPECT_FALSE(lire({"cyberlog", "a.log", "--seuil"}, o, erreur));
    EXPECT_FALSE(lire({"cyberlog", "a.log", "--seuil", "abc"}, o, erreur));
    EXPECT_FALSE(lire({"cyberlog", "a.log", "--seuil", "0"}, o, erreur));
}
