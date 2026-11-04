#ifndef CLIENT_H
#define CLIENT_H

#include "Type.h"


#define MAX_CLIENTS 100

extern Client listeClients[MAX_CLIENTS];
extern int nbClients;

void ajouterClient(void);

void modifierClient(void);

void supprimerClient(void);

void afficherListeClients(void);

#endif /* CLIENT_H */