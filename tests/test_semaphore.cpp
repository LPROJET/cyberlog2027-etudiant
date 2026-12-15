// US-13 : le sémaphore limite le nombre de threads actifs en même temps.
#include <atomic>
#include <chrono>
#include <thread>
#include "mini_test.h"
#include "parallele.h"

TEST(Semaphore, JamaisPlusDeDeuxThreadsEnMemeTemps) {
    Semaphore places(2);
    std::atomic<int> actifs(0);
    std::atomic<int> maximum(0);
    std::vector<std::thread> threads;
    for (int i = 0; i < 6; i++) {
        threads.push_back(std::thread([&] {
            places.acquerir();
            int maintenant = ++actifs;
            int vu = maximum.load();
            while (maintenant > vu && !maximum.compare_exchange_weak(vu, maintenant)) {}
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
            --actifs;
            places.liberer();
        }));
    }
    for (std::size_t i = 0; i < threads.size(); i++) threads[i].join();
    EXPECT_EQ(2, maximum.load());   // 2 : la limite est respectée ET atteinte
}

TEST(Semaphore, LiberationReveilleUnThreadEnAttente) {
    Semaphore places(1);
    places.acquerir();
    std::atomic<bool> passe(false);
    std::thread t([&] { places.acquerir(); passe = true; places.liberer(); });
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    EXPECT_FALSE(passe.load());     // toujours bloqué : la place est prise
    places.liberer();
    t.join();
    EXPECT_TRUE(passe.load());
}

TEST(Semaphore, AnalyseDeFichiersAvecFichierManquant) {
    EN_ATTENTE("US-13 : ce test a besoin de US-01 a US-06 et de US-11 deja fusionnees dans main. Supprimez cette ligne quand c'est le cas.");
    std::string d = std::string(DATA_DIR) + "/";
    std::vector<std::string> chemins;
    chemins.push_back(d + "exemple.log");
    chemins.push_back(d + "n_existe_pas.log");
    chemins.push_back(d + "crlf.log");
    chemins.push_back(d + "vide.log");
    std::vector<std::string> listeNoire(1, "203.0.113.66");

    CompteurProtege rejets;
    std::vector<int> r = analyserFichiers(chemins, listeNoire, 2, rejets);
    ASSERT_EQ(4, static_cast<int>(r.size()));
    EXPECT_EQ(4, r[0]);   // 3 règles historiques + SuccesApresEchecs (US-11)
    EXPECT_EQ(-1, r[1]);
    EXPECT_EQ(4, r[2]);
    EXPECT_EQ(0, r[3]);
    EXPECT_EQ(2, rejets.valeur());   // 1 ligne rejetée dans exemple.log + 1 dans crlf.log
}
