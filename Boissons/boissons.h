/* Responsable : DILIBERTO Andrea */
/* Module Boissons : catalogue, menu et stocks */
#ifndef BOISSONS_H
#define BOISSONS_H

#define NB_BOISSONS 5
#define TAILLE_NOM 20
#define STOCK_MAX 999

struct Boisson {
    char nom[TAILLE_NOM];
    int prix;   /* en centimes */
    int stock;  /* nombre de boissons restantes */
};

/* Remplit le catalogue (noms et prix), avec des stocks a 0 */
void init_catalogue(struct Boisson catalogue[NB_BOISSONS]);

/* Ajoute qte au stock de la boisson d'indice i (0 a 4).
   Renvoie 1 si c'est fait, 0 si i ou qte est invalide */
int ajouter_stock(struct Boisson catalogue[NB_BOISSONS], int i, int qte);

/* Renvoie 1 si la boisson d'indice i existe et est en stock, 0 sinon */
int est_disponible(const struct Boisson catalogue[NB_BOISSONS], int i);

/* Retire une boisson du stock. Renvoie 1 si c'est fait, 0 sinon */
int retirer_boisson(struct Boisson catalogue[NB_BOISSONS], int i);

/* Affiche les boissons disponibles, numerotees de 1 a 5 */
void afficher_menu(const struct Boisson catalogue[NB_BOISSONS]);

/* Affiche le stock de toutes les boissons (menu proprietaire) */
void afficher_stocks(const struct Boisson catalogue[NB_BOISSONS]);

#endif

