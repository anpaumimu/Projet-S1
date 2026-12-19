#include "boissons.h"
// initialise le tableau tab[jour][boissons]
void init_tab(int tab[7][5]);

// passe au jour suivant et affiche les bilans necessaires, en prenant en compte les semaines
void jour_suivant(struct Boisson boissons[5], int tab[7][5], int *j);

// rajoute une boisson vendu b le jour j dans le tableau tab
void enregistrer(int tab[7][5], int j, int b)!;

// affiche, par boisson et au total, son nombre de vente et sa recette totale sur un jour j
void bilan_jour(struct Boisson boissons[5], int tab[7][5], int j);

// affiche, par boisson et au total, son nombre de vente et sa recette totale sur la semaine
void bilan_semaine(struct Boisson boissons[5], int tab[7][5]);
