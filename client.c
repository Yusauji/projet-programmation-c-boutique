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
    
}