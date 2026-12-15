#include <string>
#include "mini_test.h"

// Usage : tests_unitaires              -> tous les tests
//         tests_unitaires Mutex        -> seulement ceux dont le nom contient "Mutex"
//         tests_unitaires --strict     -> refuse les tests « en attente » (pour livrer une version)
int main(int argc, char* argv[]) {
    std::string filtre;
    bool strict = false;
    for (int i = 1; i < argc; i++) {
        const std::string argument = argv[i];
        if (argument == "--strict") {
            strict = true;
        } else {
            filtre = argument;
        }
    }
    return mini_test::lancerTous(filtre, strict);
}
