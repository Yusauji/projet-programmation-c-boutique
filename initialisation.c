#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "initialisation.h"

/* Une ligne de commande*/
typedef struct {
    int indiceProduit;
    int quantite;
} LigneTest;
/*Initialisation d'une adresse*/
static void definirAdresse(Adresse *a,
                           const char *rue,
                           const char *ville,
                           const char *codePostal,
                           const char *pays)
{
    snprintf(a->rue, sizeof(a->rue), "%s", rue);
    snprintf(a->ville, sizeof(a->ville), "%s", ville);
    snprintf(a->codePostal, sizeof(a->codePostal), "%s", codePostal);
    snprintf(a->pays, sizeof(a->pays), "%s", pays);
}

/*Initialisation d'un client */
static void definirClient(Client *c,
                          int id,
                          const char *nom,
                          const char *prenom,
                          const char *email,
                          const char *telephone,
                          const Adresse *adresse)
{
    memset(c, 0, sizeof(*c));

    c->idClient = id;
    snprintf(c->nom, sizeof(c->nom), "%s", nom);
    snprintf(c->prenom, sizeof(c->prenom), "%s", prenom);
    snprintf(c->email, sizeof(c->email), "%s", email);
    snprintf(c->telephone, sizeof(c->telephone), "%s", telephone);

    c->adresse = *adresse;
    c->pointsFidelite = 0;
    c->nbCommandes = 0;
    c->capaciteCommandes = 0;
    c->commandes = NULL;
    c->actif = 1;
}

/* Calcule les montants d'une commande selon les regles du PDF.*/
static void calculerMontants(Commande *c)
{
    c->montantBrutHT = 0.0f;

    for (int i = 0; i < c->nbLignes; i++) {
        c->lignes[i].sousTotalHT =
            c->lignes[i].quantite * c->lignes[i].prixUnitaireHT;

        c->montantBrutHT += c->lignes[i].sousTotalHT;
    }

    /* Remise determinee sur le montant HT brut. */
    if (c->montantBrutHT >= 600.0f) {
        c->tauxRemise = 15.0f;
    } else if (c->montantBrutHT >= 300.0f) {
        c->tauxRemise = 10.0f;
    } else if (c->montantBrutHT >= 100.0f) {
        c->tauxRemise = 5.0f;
    } else {
        c->tauxRemise = 0.0f;
    }

    c->montantRemise =
        c->montantBrutHT * c->tauxRemise / 100.0f;

    c->montantHT = c->montantBrutHT - c->montantRemise;

    /* TVA de 20 % apres remise. */
    c->montantTVA = c->montantHT * 0.20f;

    /* Frais de port non soumis a la TVA. */
    if (c->montantBrutHT >= 60.0f) {
        c->fraisPort = 0.0f;
    } else {
        c->fraisPort = 5.90f;
    }

    c->montantTTC =
        c->montantHT + c->montantTVA + c->fraisPort;
}

/*  Ajoute une commande a un client.
 * Les lignes sont allouees dynamiquement.
 * Les stocks sont diminues pour les commandes non annulees.
 * Une commande annulee ne consomme pas de stock dans l'etat final.*/
static int ajouterCommandeTest(Boutique *b,
                               int idClient,
                               int numero,
                               Date date,
                               const char *statut,
                               const LigneTest *lignesTest,
                               int nbLignes)
{
    Client *client = NULL;
    Commande commande;
    LigneCommande *nouvellesLignes;
    Commande *nouvellesCommandes;

    memset(&commande, 0, sizeof(commande));

    /* Recherche du client. */
    for (int i = 0; i < b->nbClients; i++) {
        if (b->clients[i].idClient == idClient) {
            client = &b->clients[i];
            break;
        }
    }

    if (client == NULL || nbLignes <= 0 || lignesTest == NULL) {
        return 0;
    }

    /* Construction de la commande. */
    commande.numero = numero;
    commande.idClient = idClient;
    commande.dateCommande = date;
    snprintf(commande.statut, sizeof(commande.statut), "%s", statut);

    commande.nbLignes = nbLignes;
    commande.capaciteLignes = nbLignes;

    nouvellesLignes =
        malloc((size_t)nbLignes * sizeof(LigneCommande));

    if (nouvellesLignes == NULL) {
        return 0;
    }

    commande.lignes = nouvellesLignes;

    /* Verification des produits et des quantites. */
    for (int i = 0; i < nbLignes; i++) {
        int indice = lignesTest[i].indiceProduit;
        int quantite = lignesTest[i].quantite;

        if (indice < 0 || indice >= b->nbProduits || quantite <= 0) {
            free(commande.lignes);
            return 0;
        }

        Produit *p = &b->produits[indice];

        if (!p->actif || p->prixUnitaireHT <= 0.0f) {
            free(commande.lignes);
            return 0;
        }

        /* Une meme reference ne doit pas apparaitre deux fois. */
        for (int j = 0; j < i; j++) {
            if (lignesTest[j].indiceProduit == indice) {
                free(commande.lignes);
                return 0;
            }
        }

        /* Le stock doit suffire pour une commande non annulee. */
        if (strcmp(statut, "ANNULEE") != 0 &&
            p->quantiteStock < quantite) {
            free(commande.lignes);
            return 0;
        }

        snprintf(commande.lignes[i].refProduit,
                 sizeof(commande.lignes[i].refProduit),
                 "%s", p->reference);

        snprintf(commande.lignes[i].designation,
                 sizeof(commande.lignes[i].designation),
                 "%s", p->designation);

        commande.lignes[i].quantite = quantite;
        commande.lignes[i].prixUnitaireHT = p->prixUnitaireHT;
        commande.lignes[i].sousTotalHT =
            p->prixUnitaireHT * quantite;
    }

    /* Adresse de livraison copiee au moment de la commande. */
    commande.adresseLivraison = client->adresse;

    calculerMontants(&commande);

    /* Agrandissement du tableau dynamique des commandes du client. */
    nouvellesCommandes = realloc(
        client->commandes,
        (size_t)(client->nbCommandes + 1) * sizeof(Commande)
    );

    if (nouvellesCommandes == NULL) {
        free(commande.lignes);
        return 0;
    }

    client->commandes = nouvellesCommandes;
    client->capaciteCommandes = client->nbCommandes + 1;

    client->commandes[client->nbCommandes] = commande;
    client->nbCommandes++;

    if (strcmp(statut, "ANNULEE") != 0) {
        for (int i = 0; i < nbLignes; i++) {
            int indice = lignesTest[i].indiceProduit;
            b->produits[indice].quantiteStock -= lignesTest[i].quantite;
        }
        client->pointsFidelite += (int)(commande.montantTTC / 10.0f);
    }

    return 1;
}

/* Libere toutes les allocations de la boutique.
 * Peut aussi etre appelee apres une initialisation partielle.*/
void detruireBoutique(Boutique *b)
{
    if (b == NULL) {
        return;
    }

    if (b->clients != NULL) {
        for (int i = 0; i < b->nbClients; i++) {
            Client *client = &b->clients[i];

            if (client->commandes != NULL) {
                for (int j = 0; j < client->nbCommandes; j++) {
                    free(client->commandes[j].lignes);
                    client->commandes[j].lignes = NULL;
                }

                free(client->commandes);
                client->commandes = NULL;
            }
        }

        free(b->clients);
        b->clients = NULL;
    }

    free(b->produits);
    b->produits = NULL;

    /* Remise a zero de la structure. */
    memset(b, 0, sizeof(*b));
}

/* Initialise la boutique et charge les donnees de demonstration.
 * Retourne 1 en cas de succes, 0 en cas d'erreur. */
int initialiserDonneesTest(Boutique *b)
{
    Produit modeles[] = {
        {"PRD-0001", "Clavier mecanique",   "Informatique", 79.90f, 42, 10, 1},
        {"PRD-0002", "Souris sans fil",     "Informatique", 24.50f,  8, 15, 1},
        {"PRD-0003", "Ecran 27 pouces",     "Informatique",199.00f,  6,  5, 1},
        {"PRD-0004", "Casque audio",        "Audio",        89.90f, 25, 10, 1},
        {"PRD-0005", "Enceinte Bluetooth",  "Audio",        59.90f, 12,  8, 1},
        {"PRD-0006", "Cable HDMI 2 m",      "Accessoires",   9.90f,120, 30, 1},
        {"PRD-0007", "Hub USB-C 7 ports",   "Accessoires",  49.90f,  4, 10, 1},
        {"PRD-0008", "Disque SSD 1 To",     "Stockage",    109.00f, 18,  6, 1}
    };

    Adresse adresses[5];
    int ok = 0;

    if (b == NULL) {
        return 0;
    }

    /* Initialiser toute la structure avant la premiere allocation. */
    memset(b, 0, sizeof(*b));

    snprintf(b->nom, sizeof(b->nom), "%s", "ShopFlow");

    b->nbProduits = 0;
    b->capaciteProduits = 10;
    b->produits = malloc(
        (size_t)b->capaciteProduits * sizeof(Produit)
    );

    if (b->produits == NULL) {
        goto erreur;
    }

    for (int i = 0; i < 8; i++) {
        b->produits[i] = modeles[i];
        b->nbProduits++;
    }

    /* Deux produits sont deja en alerte : souris et hub USB-C. */

    b->nbClients = 0;
    b->capaciteClients = 8;
    b->clients = calloc(
        (size_t)b->capaciteClients, sizeof(Client)
    );

    if (b->clients == NULL) {
        goto erreur;
    }

    /* Adresses completes des cinq clients. */
    definirAdresse(&adresses[0], "12 rue de la Paix", "Paris", "75002", "France");
    definirAdresse(&adresses[1], "8 avenue Victor Hugo", "Lyon", "69002", "France");
    definirAdresse(&adresses[2], "21 rue Nationale", "Lille", "59000", "France");
    definirAdresse(&adresses[3], "5 place Bellecour", "Lyon", "69002", "France");
    definirAdresse(&adresses[4], "17 boulevard Voltaire", "Paris", "75011", "France");

    definirClient(&b->clients[0], 1, "Bernard", "Julie",
                  "julie.bernard@mail.fr", "0612345678", &adresses[0]);
    b->nbClients++;

    definirClient(&b->clients[1], 2, "Martin", "Lucas",
                  "lucas.martin@mail.fr", "0623456789", &adresses[1]);
    b->nbClients++;

    definirClient(&b->clients[2], 3, "Petit", "Emma",
                  "emma.petit@mail.fr", "0634567890", &adresses[2]);
    b->nbClients++;

    definirClient(&b->clients[3], 4, "Robert", "Hugo",
                  "hugo.robert@mail.fr", "0645678901", &adresses[3]);
    b->nbClients++;

    definirClient(&b->clients[4], 5, "Richard", "Lea",
                  "lea.richard@mail.fr", "0656789012", &adresses[4]);
    b->nbClients++;

    /* Numeros et identifiants suivants : jamais saisis manuellement. */
    b->numeroSuivant = 1007;
    b->idClientSuivant = 6;

    /* Commande 1001 : LIVREE, 3 lignes. */
    {
        const LigneTest lignes[] = {
            {0, 1}, /* Clavier */
            {1, 1}, /* Souris */
            {5, 2}  /* Deux cables HDMI */
        };

        if (!ajouterCommandeTest(
                b, 1, 1001, (Date){12, 3, 2026},
                "LIVREE", lignes, 3)) {
            goto erreur;
        }
    }

    /* Commande 1002 : EXPEDIEE, 4 lignes, plus de 600 euros HT brut. */
    {
        const LigneTest lignes[] = {
            {2, 2}, /* Deux ecrans */
            {3, 1}, /* Casque audio */
            {4, 1}, /* Enceinte Bluetooth */
            {7, 1}  /* Disque SSD */
        };

        if (!ajouterCommandeTest(
                b, 2, 1002, (Date){15, 3, 2026},
                "EXPEDIEE", lignes, 4)) {
            goto erreur;
        }
    }

    /* Commande 1003 : EN_COURS, 1 ligne. */
    {
        const LigneTest lignes[] = {
            {6, 1} /* Hub USB-C */
        };

        if (!ajouterCommandeTest(
                b, 3, 1003, (Date){18, 3, 2026},
                "EN_COURS", lignes, 1)) {
            goto erreur;
        }
    }

    /* Commande 1004 : ANNULEE, 1 ligne. */
    {
        const LigneTest lignes[] = {
            {7, 1} /* Disque SSD */
        };

        if (!ajouterCommandeTest(
                b, 4, 1004, (Date){20, 3, 2026},
                "ANNULEE", lignes, 1)) {
            goto erreur;
        }
    }

    /* Commande 1005 : LIVREE, 3 lignes. */
    {
        const LigneTest lignes[] = {
            {3, 2}, /* Deux casques */
            {4, 1}, /* Enceinte */
            {5, 3}  /* Trois cables HDMI */
        };

        if (!ajouterCommandeTest(
                b, 5, 1005, (Date){22, 3, 2026},
                "LIVREE", lignes, 3)) {
            goto erreur;
        }
    }

    /* Commande 1006 : EN_COURS, 2 lignes. */
    {
        const LigneTest lignes[] = {
            {0, 2}, /* Deux claviers */
            {1, 1}  /* Une souris */
        };

        if (!ajouterCommandeTest(
                b, 1, 1006, (Date){25, 3, 2026},
                "EN_COURS", lignes, 2)) {
            goto erreur;
        }
    }

    ok = 1;

erreur:
    if (!ok) {
        fprintf(stderr,
                "Erreur : impossible d'initialiser les donnees ShopFlow.\n");
        detruireBoutique(b);
        return 0;
    }

    return 1;
}

