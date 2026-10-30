#include <stdio.h>
#include <stdlib.h>
#include "client.h"

#define MAX_CLIENTS 100

static Client clients[MAX_CLIENTS];
static int nbClients = 0;

void ajouterClient(void)
{
    if (nbClients >= MAX_CLIENTS)
    {
        printf("La liste est pleine, impossible d'ajouter un client \n");
        return;
    }
    Client nouveau = {0};

    printf("\n Ajouter un client \n");

    printf("ID client : ");
    if (scanf("%d",&nouveau.idClient) !=1)
    {
        printf("Erreur ID invalide \n");
        return;
    }
    getchar();

    printf("Nom : ");
    fgets(nouveau.nom, sizeof(nouveau.nom), stdin);
    nouveau.nom[strcspn(nouveau.nom, "\n")] = '\0';

    printf("Prenom : ");
    fgets(nouveau.prenom, sizeof(nouveau.prenom), stdin);
    nouveau.prenom[strcspn(nouveau.prenom, "\n")] = '\0';

    printf("Email : ");
    fgets(nouveau.email, sizeof(nouveau.email), stdin);
    nouveau.email[strcspn(nouveau.email, "\n")] = '\0';

    printf("Telephone : ");
    fgets(nouveau.telephone, sizeof(nouveau.telephone), stdin);
    nouveau.telephone[strcspn(nouveau.telephone, "\n")] = '\0';

    nouveau.pointsFidelite = 0;
    nouveau.nbCommandes = 0;
    nouveau.capaciteCommandes = 0;
    nouveau.commandes = NULL;
    nouveau.actif = 1;

    clients[nbClients] = nouveau;
    nbClients++;

    printf("Client ajoute avec succes !\n");
}

void afficherListeClients(void)
{
    printf("\n Liste des clients \n");

    if (nbClients == 0) {
        printf("Aucun client enregistre.\n");
        return;
    }

    for (int i = 0; i < nbClients; i++) {
        if (clients[i].actif) {
            printf("ID : %d | Nom : %s %s | Email : %s\n",
                   clients[i].idClient,
                   clients[i].prenom,
                   clients[i].nom,
                   clients[i].email);
        }
    }
}