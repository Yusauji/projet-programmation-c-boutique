CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = GestionClients

SRC = main.c client.c commande.c Fichiers.c initialisation.c produit.c statistique.c Type.c utils.c
OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)