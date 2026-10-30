#include <stdio.h>
#include <string.h>
#include "commande.h"

#define MAX_COMMANDES 100

static Commande commandes[MAX_COMMANDES];
static int nbCommandes = 0;

void creeCommande(void)
{
    if (nbCommandes >= MAX_COMMANDES) {
        printf("Impossible : liste des commandes pleine.\n");
        return;
    }

    Commande nouvelle = {0};

    printf("\n Creer une commande \n");

    printf("ID de la commande : ");
    if (scanf("%d", &nouvelle.idCommande) != 1) {
        printf("ID invalide.\n");
        return;
    }

    printf("Montant de la commande : ");
    if (scanf("%f", &nouvelle.montant) != 1) {
        printf("Montant invalide.\n");
        return;
    }

    commandes[nbCommandes] = nouvelle;
    nbCommandes++;

    printf("Commande ajoutee avec succes !\n");
}

void afficherUneCommande(void)
{
    int id;

    printf("\n Afficher une commande \n");

    if (nbCommandes == 0) {
        printf("Aucune commande enregistree.\n");
        return;
    }

    printf("Entrez l'ID de la commande : ");

    if (scanf("%d", &id) != 1) {
        printf("ID invalide.\n");
        return;
    }

    for (int i = 0; i < nbCommandes; i++) {

        if (commandes[i].idCommande == id) {

            printf("\nCommande trouvee !\n");
            printf("ID : %d\n", commandes[i].idCommande);
            printf("Montant : %.2f euros\n", commandes[i].montant);

            return;
        }
    }

    printf("Aucune commande avec cet ID.\n");
}
