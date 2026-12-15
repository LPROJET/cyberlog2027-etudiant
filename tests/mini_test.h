#pragma once
// Mini-bibliothèque de tests : mêmes macros que GoogleTest (TEST, EXPECT_EQ, EXPECT_TRUE...).
// Pour passer à GoogleTest plus tard, il suffit de remplacer cet #include par <gtest/gtest.h>.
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

inline int& nbEchecsDuCas() {
    static int n = 0;
    return n;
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
    std::cout << "    ECHEC " << fichier << ":" << ligne << " : " << message << "\n";
    nbEchecsDuCas()++;
}

// Lance tous les tests. Retourne 0 si tout est vert, 1 sinon (utilisé par CTest et la CI).
// Option : lancerTous("Mutex") ne lance que les tests dont le nom contient "Mutex".
inline int lancerTous(const std::string& filtre = "") {
    int echoues = 0;
    int lances = 0;
    for (std::size_t i = 0; i < tousLesCas().size(); i++) {
        if (tousLesCas()[i].nom.find(filtre) == std::string::npos) continue;
        lances++;
        nbEchecsDuCas() = 0;
        std::cout << "[ RUN  ] " << tousLesCas()[i].nom << "\n";
        tousLesCas()[i].fonction();
        if (nbEchecsDuCas() == 0) {
            std::cout << "[  OK  ] " << tousLesCas()[i].nom << "\n";
        } else {
            std::cout << "[ECHEC ] " << tousLesCas()[i].nom << "\n";
            echoues++;
        }
    }
    std::cout << "\n" << lances << " tests, " << echoues << " en echec\n";
    return echoues == 0 ? 0 : 1;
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

// Test « à trous » : ce test est à écrire par vous. Il échoue tant que vous ne l'avez pas écrit.
// Remplacez la ligne  A_COMPLETER();  par vos EXPECT_... puis lancez les tests.
#define A_COMPLETER() mini_test::signaler(__FILE__, __LINE__, "ce test est a completer (voir le TODO)")
