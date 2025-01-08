#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include "bdd.h"

#define PORT 8083 // Port pour le serveur d'ajout de jeu

void handle_add_request(DemandeOperation op, BaseDeDonnees *bdd) {
    int taille = ajouterJeu(bdd, op.nomJeu, op.param);
    if (taille == -1) {
        printf("Erreur lors de l'ajout du jeu\n");
    } else {
        printf("Jeu ajouté avec succès, taille : %d\n", taille);
    }
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    BaseDeDonnees bdd;
    bdd.nbJeux = 0;

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            close(server_socket);
            exit(EXIT_FAILURE);
        }

        DemandeOperation op;
        read(client_socket, &op, sizeof(op));

        handle_add_request(op, &bdd);

        close(client_socket);
    }

    close(server_socket);
    return 0;
}