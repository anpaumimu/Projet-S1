#include <stdio.h>
#include <stdlib.h>
#include "stats.h"
#include "boissons.h"

// initialise le tableau tab[jour][boissons]
void init_tab(int tab[7][5]) {
    int j, b;
    for (j = 0; j < 7; j++) {
        for (b = 0; b < 5; b++) {
            tab[j][b] = 0;
        }
    }
}

// passe au jour suivant en affichant les bilans nécessaire
void jour_suivant(struct Boisson boissons[5], int tab[7][5], int *j) {
    bilan_jour(boissons, tab, *j);
    if (*j == 6) {                    // j d'indice 6 représente dimanche,
        bilan_semaine(boissons, tab); // c'est donc une nouvelle semaine.
        *j = 0;
        init_tab(tab);
    } else *j += 1;
}

// rajoute une boisson vendu b le jour j dans le tableau tab
void enregistrer(int tab[7][5], int j, int b) {
    tab[j][b] += 1;
}

// affiche, par boisson et au total, son nombre de vente et sa recette totale sur un jour j
void bilan_jour(struct Boisson boissons[5], int tab[7][5], int j) {
    int b, somme_nombre = 0, somme_recette = 0;
    printf("\n==========================================\n\n");
    printf("        -- bilan du jour : -- \n");
    for (b = 0; b < 5; b++) {
        printf("    - %s :\n", boissons[b].nom);
        printf("        nombre : %d ", tab[j][b]);
        somme_nombre += tab[j][b];
        printf("        recette : %d centimes\n", boissons[b].prix * tab[j][b]);
        somme_recette += boissons[b].prix * tab[j][b];
    }
    printf("    - total : \n");
    printf("        nombre : %d, recette : %d centimes\n", somme_nombre, somme_recette);

    printf("\n==========================================\n\n");

}

// affiche, par boisson et au total, son nombre de vente et sa recette totale sur la semaine
void bilan_semaine(struct Boisson boissons[5], int tab[7][5]) {
    int j, b, nombre, recette, somme_nombre = 0, somme_recette = 0;
    printf("\n==========================================\n\n");
    printf("            -- bilan de la semaine __ : \n\n");
    for (b = 0; b < 5; b++) {
        nombre = 0;
        recette = 0;
        for (j = 0; j < 7; j++) {
            nombre += tab[j][b];
            recette += boissons[b].prix * tab[j][b];
        }
        printf("    - %s :\n", boissons[b].nom);
        printf("        nombre : %d ", nombre);
        printf("        recette : %d centimes\n", recette);
        somme_nombre += nombre;
        somme_recette += recette;
    }
        printf("    - total : \n");
        printf("        nombre : %d, recette : %d centimes\n", somme_nombre, somme_recette);

        printf("\n==========================================\n\n");

}
