#include "bdd.h"
#include "client.h"

/*
 * Fonction permettant de créer un socket de connexion avec un serveur
 * Valeur renvoyée : le socket de connexion
 */
int createSocketClient()
{
    int status;
    struct addrinfo addr;
    struct addrinfo *result;

    memset(&addr, 0, sizeof(addr));
    addr.ai_family = AF_INET;
    addr.ai_flags = AI_PASSIVE;
    addr.ai_socktype = SOCK_STREAM;

    printf("Obtention des informations d'adresse...\n");
    if ((status = getaddrinfo("localhost", PORT, &addr, &result)) != 0)
    {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(status));
        exit(EXIT_FAILURE);
    }

    printf("Création du socket...\n");
    int sock = socket(result->ai_family, result->ai_socktype, result->ai_protocol);

    printf("Liaison au port %s...\n", PORT);
    bind(sock, result->ai_addr, result->ai_addrlen);

    printf("Connexion au serveur...\n");
    connect(sock, result->ai_addr, result->ai_addrlen);

    return sock;
}

int main(int argc, char *argv[])
{
    int sock = createSocketClient();
    size_t nbDemandes = 6;

    printf("Envoi du nombre de demandes au serveur...\n");
    send(sock, &nbDemandes, sizeof(size_t), 0);

    DemandeOperation exist = {EXISTE, "Echec", "http://echecetmat.com", BLOC};
    DemandeOperation ajoutGo = {AJOUT, "Go", "http:goettic.com", BLOC};
    DemandeOperation ajoutOthello = {AJOUT, "Othello", "http:oterleau.com", BLOC};
    DemandeOperation fight = {COMBAT, "Go", "", NOBLOC};
    DemandeOperation afficheJeu = {NBRE, "Go", "", BLOC};
    DemandeOperation lanceJeu = {LANCE, "Othello", "", NOBLOC};

    send(sock, &exist, sizeof(DemandeOperation), 0);
    send(sock, &ajoutGo, sizeof(DemandeOperation), 0);
    send(sock, &ajoutOthello, sizeof(DemandeOperation), 0);
    send(sock, &afficheJeu, sizeof(DemandeOperation), 0);
    send(sock, &fight, sizeof(DemandeOperation), 0);
    send(sock, &lanceJeu, sizeof(DemandeOperation), 0);

    printf("Demandes envoyées. Attente de la réponse du serveur...\n");

    char buffer[1024];
    recv(sock, buffer, 1024, 0);
    printf("Message final du serveur : %s\n", buffer);
    close(sock);

    return 0;
}