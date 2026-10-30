
#include <stdio.h>
#include <string.h>
#include "commande.h"

void creeCommande(void)
{
    Commande nouvelle = {0};

    printf("\n===== CREATION D'UNE COMMANDE =====\n");

    printf("Numero de commande : ");
    scanf("%d", &nouvelle.numero);

    printf("ID du client : ");
    scanf("%d", &nouvelle.idClient);

    printf("Date de commande (format JJ/MM/AAAA) : ");
    scanf("%15s", nouvelle.dateCommande.date);

    strcpy(nouvelle.statut, "En attente");

    nouvelle.nbLignes = 0;
    nouvelle.capaciteLignes = 0;
    nouvelle.lignes = NULL;

    nouvelle.montantBrutHT = 0;
    nouvelle.tauxRemise = 0;
    nouvelle.montantRemise = 0;
    nouvelle.montantHT = 0;
    nouvelle.montantTVA = 0;
    nouvelle.montantTTC = 0;
    nouvelle.fraisPort = 0;

    printf("\nCommande initialisee avec succes !\n");
}

void afficherUneCommande(void)
{
    Commande commande = {0};

    printf("\n===== AFFICHER UNE COMMANDE =====\n");

    printf("Numero : %d\n", commande.numero);
    printf("ID client : %d\n", commande.idClient);
    printf("Statut : %s\n", commande.statut);
    printf("Nombre de lignes : %d\n", commande.nbLignes);
    printf("Montant HT : %.2f euros\n", commande.montantHT);
    printf("Montant TVA : %.2f euros\n", commande.montantTVA);
    printf("Montant TTC : %.2f euros\n", commande.montantTTC);
}
