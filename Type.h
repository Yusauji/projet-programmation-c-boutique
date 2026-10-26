#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ================================================================
 *  CONSTANTES METIER
 * ================================================================ */

/* TVA appliquee sur le montant HT apres remise */
#define TVA 0.20f

/* Frais de port et seuil d'exoneration (des 60 EUR HT brut) */
#define FRAIS_PORT 5.90f
#define SEUIL_PORT_OFFERT 60.0f

/* Paliers de remise (sur montant HT brut) */
#define PALIER_REMISE_5   100.0f    /* >= 100 EUR => 5 %  */
#define PALIER_REMISE_10  300.0f    /* >= 300 EUR => 10 % */
#define PALIER_REMISE_15  600.0f    /* >= 600 EUR => 15 % */

/* Statuts de commande (max 19 caracteres + '\0') */
#define STATUT_EN_COURS   "EN_COURS"
#define STATUT_EXPEDIEE   "EXPEDIEE"
#define STATUT_LIVREE     "LIVREE"
#define STATUT_ANNULEE    "ANNULEE"

/* Tailles des champs de saisie */
#define TAILLE_REFERENCE     12   /* "PRD-0001" + '\0' */
#define TAILLE_DESIGNATION  60
#define TAILLE_CATEGORIE    30
#define TAILLE_NOM           50
#define TAILLE_EMAIL         80
#define TAILLE_TELEPHONE     15
#define TAILLE_STATUT        20
#define TAILLE_RUE           80
#define TAILLE_VILLE         50
#define TAILLE_CODE_POSTAL    6   /* 5 chiffres + '\0' */
#define TAILLE_PAYS          50
#define TAILLE_NOM_BOUTIQUE  50

/* Capacites initiales d'allocation dynamique */
#define CAPACITE_INIT_PRODUITS  10
#define CAPACITE_INIT_CLIENTS    8
#define CAPACITE_INIT_LIGNES     4
#define CAPACITE_INIT_COMMANDES  2

/* ================================================================
 *  STRUCTURES DE DONNEES
 * ================================================================ */

/* - Date - */
typedef struct {
    int jour;     /* 1 a 31, valide selon le mois */
    int mois;     /* 1 a 12 (janvier = 1) */
    int annee;    /* 2000 a 2100 (gestion bissextile) */
} Date;

/* - Adresse - */
typedef struct {
    char rue[TAILLE_RUE];
    char ville[TAILLE_VILLE];
    char codePostal[TAILLE_CODE_POSTAL];
    char pays[TAILLE_PAYS];
} Adresse;

/* - Produit - */
typedef struct {
    char reference[TAILLE_REFERENCE];   /* unique, non vide */
    char designation[TAILLE_DESIGNATION];
    char categorie[TAILLE_CATEGORIE];
    float prixUnitaireHT;               /* > 0 */
    int   quantiteStock;                /* >= 0 */
    int   seuilAlerte;                  /* >= 0 */
    int   actif;                        /* 0 ou 1 (suppression logique) */
} Produit;

/* - LigneCommande - */
typedef struct {
    char refProduit[TAILLE_REFERENCE];  /* doit exister au catalogue */
    char designation[TAILLE_DESIGNATION]; /* figee au moment de la vente */
    int   quantite;                     /* 1 a stock dispo */
    float prixUnitaireHT;                /* > 0, fige au moment de la vente */
    float sousTotalHT;                  /* calcule : quantite * prixUnitaireHT */
} LigneCommande;

/* -  Command - */
typedef struct {
    int        numero;                  /* unique, attribue par Boutique */
    int        idClient;                /* doit exister */
    Date       dateCommande;            /* structure imbriquee */
    char       statut[TAILLE_STATUT];   /* EN_COURS / EXPEDIEE / LIVREE / ANNULEE */
    int        nbLignes;                /* nombre de lignes reelles */
    int        capaciteLignes;          /* taille allouee du tableau */
    LigneCommande *lignes;              /* tableau dynamique (malloc) */
    float      montantBrutHT;           /* somme des sous-totaux */
    float      tauxRemise;              /* 0, 5, 10 ou 15 */
    float      montantRemise;           /* montantBrutHT * tauxRemise / 100 */
    float      montantHT;               /* montantBrutHT - montantRemise */
    float      montantTVA;              /* montantHT * TVA */
    float      fraisPort;               /* 0 ou FRAIS_PORT */
    float      montantTTC;              /* montantHT + montantTVA + fraisPort */
    Adresse    adresseLivraison;        /* recopiee a la creation */
} Commande;

/* - Client - */
typedef struct {
    int        idClient;                /* unique, attribue par Boutique */
    char       nom[TAILLE_NOM];
    char       prenom[TAILLE_NOM];
    char       email[TAILLE_EMAIL];     /* contient @, unique */
    char       telephone[TAILLE_TELEPHONE];
    Adresse    adresse;                 /* structure imbriquee */
    int        pointsFidelite;           /* >= 0, calcule */
    int        nbCommandes;              /* nombre de commandes reelles */
    int        capaciteCommandes;       /* taille allouee du tableau */
    Commande  *commandes;               /* tableau dynamique (malloc) */
    int        actif;                    /* 0 ou 1 (suppression logique) */
} Client;

/* - Boutique (structure racine) - */
typedef struct {
    char     nom[TAILLE_NOM_BOUTIQUE];
    Produit *produits;                   /* tableau dynamique (malloc) */
    int      nbProduits;
    int      capaciteProduits;
    Client  *clients;                    /* tableau dynamique (malloc) */
    int      nbClients;
    int      capaciteClients;
    int      numeroSuivant;              /* compteur de numeros de commande */
    int      idClientSuivant;            /* compteur d'identifiants clients */
} Boutique;

#endif /* TYPES_H */
