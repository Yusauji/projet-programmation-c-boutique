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
    if (scanf("%d", &nouveau.idClient) != 1)
    {
        printf("Erreur ID invalide \n");
        return;
    }

    printf("Nom : ");
    scanf(" %49[^\n]", nouveau.nom);

    printf("Prenom : ");
    scanf(" %49[^\n]", nouveau.prenom);

    printf("Email : ");
    scanf(" %79s", nouveau.email);

    printf("Telephone : ");
    scanf(" %14s", nouveau.telephone);

    nouveau.pointsFidelite = 0;
    nouveau.nbCommandes = 0;
    nouveau.capaciteCommandes = 0;
    nouveau.commandes = NULL;
    nouveau.actif = 1;

    clients[nbClients] = nouveau;
    nbClients++;

    printf("Client ajoute avec succes !\n");
}

void modifierClient(void)
{
    int id;
    int trouve = 0;

    printf("\n--Modifier Client--\n");
    printf("ID client : ");
    if (scanf("%d",&id)!=1)
    {
        printf("Erreur ID invalide \n");
        return;
    }
    for (int i = 0; i < nbClients; i++)
    {
        if (listeClients[i].idClient == id && listeClients[i].actif == 1);
    }
    trouve = 1;
    printf("\nClient trouve\n");
    printf("Nouveau nom : ");
    scanf(" %49[^\n]", listeClients[i].nom);

    printf("Nouveau prenom : ");
    scanf(" %49[^\n]", listeClients[i].prenom);

    printf("Nouvel email : ");
    scanf(" %79s", listeClients[i].email);

    printf("Nouveau telephone : ");
    scanf(" %14s", listeClients[i].telephone);

    printf("\nClient modifie avec succes !\n");
    break;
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