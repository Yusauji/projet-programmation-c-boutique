#ifndef CLIENT_H
#define CLIENT_H

#include "Type.h"


extern Client *listeClients;
extern int     nbClients;
extern int     capaciteClients;

void ajouterClient(void);

void modifierClient(void);

void supprimerClient(void);

void afficherListeClients(void);

#endif /* CLIENT_H */