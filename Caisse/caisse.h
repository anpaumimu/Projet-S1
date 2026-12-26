/* Responsable : SOULIER Adrien */
#ifndef CAISSE_H
#define CAISSE_H

#define NB_PIECES 6

struct Caisse {
    int valeurs[NB_PIECES]; /* 200, 100, 50, 20, 10, 5 */
    int stock[NB_PIECES];   /* quantite de chaque piece en caisse */
};

void init_caisse(struct Caisse *caisse);
int est_piece_valide(int piece);
int index_piece(int piece);
int ajouter_pieces(struct Caisse *caisse, int piece, int qte);
int total_caisse(const struct Caisse *caisse);

int calculer_rendu(const struct Caisse *caisse, int monnaie_a_rendre, int rendu[NB_PIECES]);
int valider_transaction(struct Caisse *caisse, int insere[NB_PIECES], int prix_centimes, int rendu[NB_PIECES]);
void rembourser_client(int insere[NB_PIECES]);
void afficher_etat_caisse(const struct Caisse *caisse);

#endif
