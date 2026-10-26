#ifndef _PRODUIT_H_
#define _PRODUIT_H_


#include "Type.h"
#include "utils.h"

/* ============================================================
 *  GESTION DES PRODUITS
 * ============================================================ */

/* Affiche le menu des actions possibles sur les produits
   (ajouter, modifier, supprimer, etc.) et renvoie le choix de l'utilisateur */
int   menuProduits(Boutique *b);

/* Demande à l'utilisateur les infos d'un nouveau produit
   et l'ajoute dans la boutique */
void  ajouterProduit(Boutique *b);

/* Recherche un produit et permet de modifier ses informations */
void  modifierProduit(Boutique *b);

/* Supprime un produit de la boutique */
void  supprimerProduit(Boutique *b);

/* Affiche la liste de TOUS les produits de la boutique */
void  afficherCatalogue(Boutique *b);

/* Demande un mot-clé (référence, nom...) et cherche les produits
   qui correspondent */
void  rechercherProduit(Boutique *b);

/* Affiche uniquement les produits dont le stock est faible
   (en dessous du seuil d'alerte) */
void  afficherProduitsEnAlerte(Boutique *b);

/* ============================================================
 *  FONCTIONS UTILITAIRES (utilisées en interne par les fonctions ci-dessus)
 * ============================================================ */

/* Cherche un produit par sa référence.
   Renvoie un POINTEUR vers le produit trouvé, ou NULL s'il n'existe pas */
Produit* trouverProduitParReference(Boutique *b, const char *reference);

/* Vérifie si une référence existe déjà dans la boutique.
   Renvoie 1 (vrai) si elle existe, 0 (faux) sinon.
   Sert à éviter les doublons lors de l'ajout d'un produit */
int      referenceProduitExiste(Boutique *b, const char *reference);

/* Vérifie si un produit est utilisé dans une commande NON annulée.
   Renvoie 1 si oui, 0 si non.
   Sert à empêcher la suppression d'un produit déjà commandé */
int      produitUtiliseDansCommandeNonAnnulee(Boutique *b, const char *reference);

/* Affiche les informations détaillées d'UN seul produit
   (référence, nom, prix, stock, etc.) */
void     afficherProduit(const Produit *p);

#endif
