/**
 * @file reseau.h
 * @brief FOURNI : cache les différences entre Windows (Winsock) et Linux pour les sockets (US-14).
 *
 * Vous n'avez rien à modifier ici.
 */
#pragma once
#include <string>

#ifdef _WIN32
  #include <winsock2.h>
  #include <ws2tcpip.h>
  using socket_t = SOCKET;
  constexpr socket_t SOCKET_INVALIDE = INVALID_SOCKET;
  constexpr int FLAGS_ENVOI = 0;
  inline bool reseau_init() { WSADATA d; return WSAStartup(MAKEWORD(2, 2), &d) == 0; }
  inline void reseau_fin() { WSACleanup(); }
  inline void fermer(socket_t s) { closesocket(s); }
  inline void fermer_ecriture(socket_t s) { shutdown(s, SD_SEND); }
#else
  #include <arpa/inet.h>
  #include <netinet/in.h>
  #include <sys/socket.h>
  #include <unistd.h>
  using socket_t = int;
  constexpr socket_t SOCKET_INVALIDE = -1;
  constexpr int FLAGS_ENVOI = MSG_NOSIGNAL;   // pas de signal si le client a deja raccroche
  inline bool reseau_init() { return true; }
  inline void reseau_fin() {}
  inline void fermer(socket_t s) { close(s); }
  inline void fermer_ecriture(socket_t s) { shutdown(s, SHUT_WR); }
#endif

/**
 * @brief Envoie un texte suivi d'un '\n'.
 *
 * send() peut n'envoyer qu'une partie des octets : on recommence jusqu'au bout.
 * @param s La socket connectée.
 * @param texte Le texte à envoyer, sans '\n'.
 * @return false si l'envoi a échoué.
 */
inline bool envoyer_ligne(socket_t s, const std::string& texte) {
    std::string t = texte + "\n";
    size_t envoye = 0;
    while (envoye < t.size()) {
        int n = send(s, t.c_str() + envoye, static_cast<int>(t.size() - envoye), FLAGS_ENVOI);
        if (n <= 0) return false;
        envoye += static_cast<size_t>(n);
    }
    return true;
}
