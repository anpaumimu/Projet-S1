/* Responsable SOULIER Adrien*/
#include <stdio.h>
#include "caisse.h"

void init_caisse(struct Caisse *caisse) {
    const int valeurs_init[NB_PIECES] = {200, 100, 50, 20, 10, 5};
    int i;
    for (i = 0; i < NB_PIECES; i++) {
        caisse->valeurs[i] = valeurs_init[i];
        caisse->stock[i] = 5;
    }
}

int est_piece_valide(int piece) {
    return index_piece(piece) != -1;
}

int index_piece(int piece) {
    switch (piece) {
        case 200: return 0;
        case 100: return 1;
        case 50:  return 2;
        case 20:  return 3;
        case 10:  return 4;
        case 5:   return 5;
        default:  return -1;
    }
}

int ajouter_pieces(struct Caisse *caisse, int piece, int qte) {
    int idx = index_piece(piece);
    if (idx == -1 || qte <= 0) {
        return 0;
    }
    caisse->stock[idx] += qte;
    return 1;
}

int total_caisse(const struct Caisse *caisse) {
    int i, total = 0;
    for (i = 0; i < NB_PIECES; i++) {
        total += caisse->valeurs[i] * caisse->stock[i];
    }
    return total;
}

static int essai_rendu(const struct Caisse *caisse, int debut, int monnaie, int rendu[NB_PIECES]) {
    int i, reste = monnaie;
    for (i = 0; i < NB_PIECES; i++) {
        rendu[i] = 0;
    }
    for (i = debut; i < NB_PIECES; i++) {
        int nb = reste / caisse->valeurs[i];
        if (nb > caisse->stock[i]) {
            nb = caisse->stock[i];
        }
        rendu[i] = nb;
        reste -= nb * caisse->valeurs[i];
    }
    return reste == 0;
}

int calculer_rendu(const struct Caisse *caisse, int monnaie_a_rendre, int rendu[NB_PIECES]) {
    int i, debut;

    if (monnaie_a_rendre < 0) {
        for (i = 0; i < NB_PIECES; i++) rendu[i] = 0;
        return 0;
    }
    for (debut = 0; debut < NB_PIECES; debut++) {
        if (essai_rendu(caisse, debut, monnaie_a_rendre, rendu)) {
            return 1;
        }
    }
    for (i = 0; i < NB_PIECES; i++) rendu[i] = 0;
    return 0;
}

int valider_transaction(struct Caisse *caisse, int insere[NB_PIECES], int prix_centimes, int rendu[NB_PIECES]) {
    struct Caisse copie = *caisse;
    int i, total_insere = 0, monnaie;
    for (i = 0; i < NB_PIECES; i++) {
        if (insere[i] < 0) {
            return 0;
        }
        total_insere += insere[i] * caisse->valeurs[i];
        copie.stock[i] += insere[i];
    }
    if (total_insere < prix_centimes) {
        return 0;
    }
    monnaie = total_insere - prix_centimes;
    if (!calculer_rendu(&copie, monnaie, rendu)) {
        return 0;
    }
    for (i = 0; i < NB_PIECES; i++) {
        copie.stock[i] -= rendu[i];
        insere[i] = 0;
    }
    *caisse = copie;
    return 1;
}

void rembourser_client(int insere[NB_PIECES]) {
    const int valeurs[NB_PIECES] = {200, 100, 50, 20, 10, 5};
    int i, total = 0;
    printf("\n      -- Remboursement client --\n");
    for (i = 0; i < NB_PIECES; i++) {
        if (insere[i] > 0) {
            printf("%d piece(s) de %d centimes\n", insere[i], valeurs[i]);
            total += insere[i] * valeurs[i];
            insere[i] = 0;
        }
    }
    printf("    Total rembourse : %d,%02d EUR\n", total / 100, total % 100);
}

void afficher_etat_caisse(const struct Caisse *caisse) {
    int i, total = total_caisse(caisse);
    printf("\n--- Etat de la caisse ---\n");
    for (i = 0; i < NB_PIECES; i++) {
        printf("Piece %3d c : %d\n", caisse->valeurs[i], caisse->stock[i]);
    }
    printf("Total en caisse : %d,%02d EUR (%d centimes)\n", total / 100, total % 100, total);
}

void afficher_caisse(const struct Caisse *caisse) {
    int i;
    for (i = 0; i < NB_PIECES; i++) {
        if (i > 0) printf(" / ");
        printf("%d : %d", caisse->valeurs[i], caisse->stock[i]);
    }
    printf("\n");
}
    printf("Total en caisse : %d,%02d EUR (%d centimes)\n", total / 100, total % 100, total);
}
