// US-13 : un compteur partagé par plusieurs threads.
// ATTENTION : un compteur NON protégé peut réussir ces tests "par chance".
// La preuve définitive vient de ThreadSanitizer (étape de la CI sous Linux).
#include <thread>
#include "compteur.h"
#include "mini_test.h"

TEST(Mutex, CompteurNeufVautZero) {
    CompteurProtege c;
    EXPECT_EQ(0, c.valeur());
}

TEST(Mutex, AjouterAugmenteLaValeur) {
    CompteurProtege c;
    c.ajouter(5);
    c.ajouter(7);
    EXPECT_EQ(12, c.valeur());
}

TEST(Mutex, QuatreThreadsAjoutentEnMemeTemps) {
    CompteurProtege c;
    std::vector<std::thread> threads;
    for (int i = 0; i < 4; i++) {
        threads.push_back(std::thread([&c] {
            for (int k = 0; k < 50000; k++) c.ajouter(1);
        }));
    }
    for (std::size_t i = 0; i < threads.size(); i++) threads[i].join();
    EXPECT_EQ(200000, c.valeur());
}
