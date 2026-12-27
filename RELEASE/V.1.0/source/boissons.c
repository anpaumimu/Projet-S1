/* Responsable : DILIBERTO Andrea */
#include <stdio.h>
#include "boissons.h"

void init_catalogue(struct Boisson catalogue[NB_BOISSONS]) {
    const struct Boisson depart[NB_BOISSONS] = {
        {"Cappuccino", 80, 1},
        {"Expresso", 70, 1},
        {"Chocolat", 120, 1},
        {"The citron", 110, 1},
        {"Potage", 180, 1}
    };
    int i;
    for (i = 0; i < NB_BOISSONS; i++) {
        catalogue[i] = depart[i];
    }
}

int ajouter_stock(struct Boisson catalogue[NB_BOISSONS], int i, int qte) {
    if (i < 0 || i >= NB_BOISSONS) {
        return 0;
    }
    if (qte < 0 || qte > STOCK_MAX - catalogue[i].stock) {
        return 0;
    }
    catalogue[i].stock += qte;
    return 1;
}

int est_disponible(const struct Boisson catalogue[NB_BOISSONS], int i) {
    if (i < 0 || i >= NB_BOISSONS) {
        return 0;
    }
    return catalogue[i].stock > 0;
}

int retirer_boisson(struct Boisson catalogue[NB_BOISSONS], int i) {
    if (!est_disponible(catalogue, i)) {
        return 0;
    }
    catalogue[i].stock--;
    return 1;
}

int afficher_menu(const struct Boisson catalogue[NB_BOISSONS]) {
    int i, nb = 0;
    printf("        -- Boissons disponibles --\n\n");
    for (i = 0; i < NB_BOISSONS; i++) {
        if (est_disponible(catalogue, i)) {
            printf("    %d-     |    %-12s %d,%02d EUR\n", i + 1, catalogue[i].nom,
                   catalogue[i].prix / 100, catalogue[i].prix % 100);
            nb++;
        }
    }
    if (nb == 0) {
        printf("    Aucune boisson disponible.\n\n");
        return 0;
    }
    printf("\n==========================================\n\n");
    return 1;
}

void afficher_stocks(const struct Boisson catalogue[NB_BOISSONS]) {
    int i;
    printf("\n          -- Stocks --            \n");
    for (i = 0; i < NB_BOISSONS; i++) {
        printf("    %d-     |    %-12s : %d\n", i + 1, catalogue[i].nom, catalogue[i].stock);
    }
}
