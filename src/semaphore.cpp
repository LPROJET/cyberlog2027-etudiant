/**
 * @file semaphore.cpp
 * @brief Le sémaphore avec condition_variable (US-13).
 */
#include "semaphore.h"

void Semaphore::acquerir() {
    std::unique_lock<std::mutex> garde(verrou_);
    attente_.wait(garde, [this] { return places_ > 0; });   // dort tant qu'il n'y a plus de place
    places_--;
}

void Semaphore::liberer() {
    {
        std::lock_guard<std::mutex> garde(verrou_);
        places_++;
    }
    attente_.notify_one();                                   // réveille un thread qui attend
}
