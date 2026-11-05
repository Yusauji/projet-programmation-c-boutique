#include <stdio.h>
#include <string.h>
#include "statistique.h"

void afficherChiffreAffaires(const Boutique *boutique)
{
    float chiffreAffairesHT = 0.0f;
    float chiffreAffairesTTC = 0.0f;
    int nombreCommandes = 0;

    if (boutique == NULL) {
        printf("Erreur : boutique inexistante.\n");
        return;
    }
    for (int i = 0; i < boutique->nbClients; i++) {
        const Client *client = &boutique->clients[i];

        /* Parcours des commandes de chaque client. */
        for (int j = 0; j < client->nbCommandes; j++) {
            const Commande *commande = &client->commandes[j];

            /* Les commandes annulees ne comptent pas. */
            if (strcmp(commande->statut, "ANNULEE") == 0) {
                continue;
            }
            
            chiffreAffairesHT += commande->montantHT;
            chiffreAffairesTTC += commande->montantTTC;
            nombreCommandes++;
        }
    }

    printf("\nCHIFFRE D'AFFAIRES\n");
    printf("Boutique             : %s\n", boutique->nom);
    printf("Commandes prises en compte : %d\n", nombreCommandes);
    printf("Chiffre d'affaires HT  : %.2f EUR\n", chiffreAffairesHT);
    printf("Chiffre d'affaires TTC : %.2f EUR\n", chiffreAffairesTTC);
}
