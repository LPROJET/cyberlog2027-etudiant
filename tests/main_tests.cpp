#include "mini_test.h"

// Usage : tests_unitaires            -> tous les tests
//         tests_unitaires Mutex      -> seulement ceux dont le nom contient "Mutex"
int main(int argc, char* argv[]) {
    return mini_test::lancerTous(argc > 1 ? argv[1] : "");
}
