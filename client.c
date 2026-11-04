#include <stdio.h>
#include <stdlib.h>
#include "client.h"

#ifndef MAX_CLIENTS
#define MAX_CLIENTS 100
#endif

/* Pas de "static" : ces variables sont déclarées "extern" dans client.h */
extern Client listeClients[MAX_CLIENTS];
int nbClients = 0;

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
        while (getchar() != '\n');   /* vide le buffer */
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

    listeClients[nbClients] = nouveau;
    nbClients++;

    printf("Client ajoute avec succes !\n");
}

void modifierClient(void)
{
    int id;
    int trouve = 0;

    printf("\n--Modifier Client--\n");
    printf("ID client : ");
    if (scanf("%d", &id) != 1)
    {
        printf("Erreur ID invalide \n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < nbClients; i++)
    {
        if (listeClients[i].idClient == id && listeClients[i].actif == 1)
        {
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
    }

    if (!trouve)
        printf("Client introuvable.\n");
}

void supprimerClient(void)
{
    int id;

    printf("\n===== SUPPRIMER UN CLIENT =====\n");

    printf("ID du client a supprimer : ");
    if (scanf("%d", &id) != 1)
    {
        printf("ID invalide.\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < nbClients; i++)
    {
        if (listeClients[i].idClient == id && listeClients[i].actif == 1)
        {
            listeClients[i].actif = 0;
            printf("\nClient supprime avec succes !\n");
            return;
        }
    }

    printf("Client introuvable.\n");
}

void afficherListeClients(void)
{
    int trouve = 0;

    printf("\n===== LISTE DES CLIENTS =====\n");

    if (nbClients == 0)
    {
        printf("Aucun client enregistre.\n");
        return;
    }

    for (int i = 0; i < nbClients; i++)
    {
        if (listeClients[i].actif == 1)
        {
            trouve = 1;

            printf("\n----------------------------\n");
            printf("ID : %d\n", listeClients[i].idClient);
            printf("Nom : %s\n", listeClients[i].nom);
            printf("Prenom : %s\n", listeClients[i].prenom);
            printf("Email : %s\n", listeClients[i].email);
            printf("Telephone : %s\n", listeClients[i].telephone);
            printf("Points fidelite : %d\n", listeClients[i].pointsFidelite);
            printf("Nombre de commandes : %d\n", listeClients[i].nbCommandes);
        }
    }

    if (!trouve)
        printf("Aucun client actif.\n");
}