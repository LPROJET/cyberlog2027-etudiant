/**
 * @file compteur.h
 * @brief Compteurs partagés entre plusieurs threads (US-13, réutilisés par le serveur US-14).
 */
#pragma once
#include <mutex>

/**
 * @brief Un compteur que plusieurs threads peuvent augmenter en même temps.
 *
 * Le mutex `verrou_` garantit qu'un seul thread modifie `total_` à la fois.
 */
class CompteurProtege {
public:
    /**
     * @brief Ajoute n au total, sous la protection du verrou.
     * @param n La valeur à ajouter.
     */
    void ajouter(int n);

    /**
     * @brief Lit le total, sous la protection du verrou.
     * @return La valeur actuelle du compteur.
     */
    int valeur() const;

private:
    int total_ = 0;
    mutable std::mutex verrou_; ///< `mutable` : on peut verrouiller même dans une méthode const.
};

/**
 * @brief Le même compteur, SANS protection : il sert à montrer une data race.
 *
 * À ne jamais utiliser dans un vrai programme. Le serveur `serveur_sans_mutex` l'utilise
 * pour que les étudiants voient des mises à jour perdues.
 */
class CompteurNonProtege {
public:
    /**
     * @brief Ajoute n au total, sans aucune protection.
     * @param n La valeur à ajouter.
     */
    void ajouter(int n) { total_ += n; }

    /**
     * @brief Lit le total, sans aucune protection.
     * @return La valeur actuelle du compteur.
     */
    int valeur() const { return total_; }

private:
    int total_ = 0;
};
