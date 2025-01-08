#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include "bdd.h"

#define PORT 8080

void send_request(DemandeOperation op) {
    int sock = 0;
    struct sockaddr_in serv_addr;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed \n");
        return;
    }

    send(sock, &op, sizeof(op), 0);
    printf("Request sent\n");

    close(sock);
}

int main() {
    DemandeOperation op1 = {AJOUT, "Go", "goettic.com", BLOC};
    DemandeOperation op2 = {AJOUT, "Othello", "oterleau.com", BLOC};
    DemandeOperation op3 = {SUPPR, "Go", "", BLOC};
    DemandeOperation op4 = {COMBAT, "Othello", "", NON_BLOC};
    DemandeOperation op5 = {LANCE, "Othello", "", NON_BLOC};

    send_request(op1);
    send_request(op2);
    send_request(op3);
    send_request(op4);
    send_request(op5);

    return 0;
}