#pragma once
// Mini-bibliothèque de tests : mêmes macros que GoogleTest (TEST, EXPECT_EQ, EXPECT_TRUE...).
// Pour passer à GoogleTest plus tard, il suffit de remplacer cet #include par <gtest/gtest.h>.
//
// Un test peut avoir TROIS états :
//   OK       : tous ses EXPECT_... sont vrais ;
//   ECHEC    : au moins un EXPECT_... est faux (la CI devient rouge) ;
//   EN ATTENTE : le test est marqué EN_ATTENTE(...) ou A_COMPLETER() : « pas encore à faire ».
//                Il ne fait pas échouer la CI. Le mode strict (--strict) le refuse : c'est ce que
//                vérifie la livraison (tag vX.Y.Z) pour s'assurer qu'il ne reste plus rien en attente.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace mini_test {

struct Cas {
    std::string nom;
    void (*fonction)();
};

inline std::vector<Cas>& tousLesCas() {
    static std::vector<Cas> cas;
    return cas;
}

// Nombre d'échecs du test en cours (les échecs d'un test « en attente » ne comptent pas).
inline int& nbEchecsDuCas() {
    static int n = 0;
    return n;
}

// Vrai si le test en cours est marqué « en attente ».
inline bool& casEnAttente() {
    static bool attente = false;
    return attente;
}

struct Enregistreur {
    Enregistreur(const std::string& nom, void (*fonction)()) {
        tousLesCas().push_back(Cas{nom, fonction});
    }
};

template <typename T>
std::string texte(const T& valeur) {
    std::ostringstream flux;
    flux << valeur;
    return flux.str();
}

inline void signaler(const char* fichier, int ligne, const std::string& message) {
    if (casEnAttente()) {
        // Test en attente : on montre ce qui échouerait, sans le compter comme un échec.
        std::cout << "    (en attente) " << fichier << ":" << ligne << " : " << message << "\n";
        return;
    }
    std::cout << "    ECHEC " << fichier << ":" << ligne << " : " << message << "\n";
    nbEchecsDuCas()++;
}

// Faut-il quand même exécuter le corps d'un test en attente ? Non (valeur modifiable : le
// compilateur ne peut pas en faire une constante, donc aucun avertissement « code inatteignable »).
inline bool& executerLesTestsEnAttente() {
    static bool executer = false;
    return executer;
}

// Marque le test en cours « en attente » (voir les macros EN_ATTENTE et A_COMPLETER).
// Retourne true quand le reste du test doit être sauté.
inline bool enAttente(const char* fichier, int ligne, const std::string& raison) {
    std::cout << "    EN ATTENTE " << fichier << ":" << ligne << " : " << raison << "\n";
    casEnAttente() = true;
    return !executerLesTestsEnAttente();
}

// Lance tous les tests. Retourne 0 si aucun test n'échoue, 1 sinon (utilisé par CTest et la CI).
// Option : lancerTous("Mutex") ne lance que les tests dont le nom contient "Mutex".
// Mode strict : retourne 2 s'il reste des tests en attente (utilisé pour livrer une version).
inline int lancerTous(const std::string& filtre = "", bool strict = false) {
    int echoues = 0;
    int enAttenteTotal = 0;
    int lances = 0;
    for (std::size_t i = 0; i < tousLesCas().size(); i++) {
        if (tousLesCas()[i].nom.find(filtre) == std::string::npos) continue;
        lances++;
        nbEchecsDuCas() = 0;
        casEnAttente() = false;
        std::cout << "[ RUN  ] " << tousLesCas()[i].nom << "\n";
        tousLesCas()[i].fonction();
        if (nbEchecsDuCas() > 0) {
            std::cout << "[ECHEC ] " << tousLesCas()[i].nom << "\n";
            echoues++;
        } else if (casEnAttente()) {
            std::cout << "[ATTENTE] " << tousLesCas()[i].nom << "\n";
            enAttenteTotal++;
        } else {
            std::cout << "[  OK  ] " << tousLesCas()[i].nom << "\n";
        }
    }
    std::cout << "\n" << lances << " tests, " << echoues << " en echec, " << enAttenteTotal
              << " en attente\n";
    if (echoues > 0) return 1;
    if (strict && enAttenteTotal > 0) {
        std::cout << "Mode strict : il reste " << enAttenteTotal
                  << " test(s) en attente. Ecrivez-les ou supprimez la ligne EN_ATTENTE.\n";
        return 2;
    }
    return 0;
}

}  // namespace mini_test

#define TEST(suite, nom)                                                              \
    static void test_##suite##_##nom();                                               \
    static mini_test::Enregistreur enregistreur_##suite##_##nom(#suite "." #nom,      \
                                                                test_##suite##_##nom); \
    static void test_##suite##_##nom()

#define EXPECT_TRUE(condition)                                                        \
    do {                                                                              \
        if (!(condition))                                                             \
            mini_test::signaler(__FILE__, __LINE__,                                   \
                                std::string("attendu vrai : ") + #condition);         \
    } while (0)

#define EXPECT_FALSE(condition)                                                       \
    do {                                                                              \
        if (condition)                                                                \
            mini_test::signaler(__FILE__, __LINE__,                                   \
                                std::string("attendu faux : ") + #condition);         \
    } while (0)

#define EXPECT_EQ(attendu, obtenu)                                                    \
    do {                                                                              \
        const auto valeurAttendue = (attendu);                                        \
        const auto valeurObtenue = (obtenu);                                          \
        if (!(valeurAttendue == valeurObtenue))                                       \
            mini_test::signaler(__FILE__, __LINE__,                                   \
                                std::string(#obtenu) + " vaut " +                     \
                                    mini_test::texte(valeurObtenue) + " au lieu de " + \
                                    mini_test::texte(valeurAttendue));                \
    } while (0)

// Comme EXPECT_EQ, mais arrête le test en cas d'échec (utile avant d'écrire alertes[0]).
#define ASSERT_EQ(attendu, obtenu)                                                    \
    do {                                                                              \
        const auto valeurAttendue = (attendu);                                        \
        const auto valeurObtenue = (obtenu);                                          \
        if (!(valeurAttendue == valeurObtenue)) {                                     \
            mini_test::signaler(__FILE__, __LINE__,                                   \
                                std::string(#obtenu) + " vaut " +                     \
                                    mini_test::texte(valeurObtenue) + " au lieu de " + \
                                    mini_test::texte(valeurAttendue));                \
            return;                                                                   \
        }                                                                             \
    } while (0)

// Test « à trous » : ce test est à écrire par vous. Il est « en attente » (la CI reste verte)
// tant qu'il contient cette ligne. Remplacez  A_COMPLETER();  par vos EXPECT_... puis lancez
// les tests : le test devient actif, donc OK s'il est juste, ECHEC sinon.
#define A_COMPLETER() \
    mini_test::enAttente(__FILE__, __LINE__, "ce test est a completer (voir le TODO)")

// Test déjà écrit, mais dont le code à tester n'existe pas encore : mettez cette ligne en première
// ligne du test. Il est « en attente » (la CI reste verte). Quand vous commencez la story,
// SUPPRIMEZ la ligne : le test devient rouge, vous écrivez le code, il devient vert.
// Le reste du test n'est pas exécuté : un test en attente ne peut ni échouer ni ralentir la CI.
#define EN_ATTENTE(raison) \
    if (mini_test::enAttente(__FILE__, __LINE__, raison)) return
