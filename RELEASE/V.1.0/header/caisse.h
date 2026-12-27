/* Responsable : SOULIER Adrien */
#ifndef CAISSE_H
#define CAISSE_H
#define NB_PIECES 6

struct Caisse {
    int valeurs[NB_PIECES]; /* 200, 100, 50, 20, 10, 5 */
    int stock[NB_PIECES];   /* quantite de chaque piece en caisse */
};

void init_caisse(struct Caisse *caisse); /*Initialise la caisse avec les valeurs officielles et un stock a 0*/
int est_piece_valide(int piece); /* Vérifie si la piece est accepté*/
int index_piece(int piece); /*Retourne l'indice associé à chaque pièce*/
int ajouter_pieces(struct Caisse *caisse, int piece, int qte);/*Ajoute les piece dans la caisse*/
int total_caisse(const struct Caisse *caisse);/* Calcule le montant total present dans la caisse*/
int calculer_rendu(const struct Caisse *caisse, int monnaie_a_rendre, int rendu[NB_PIECES]); /*Calcule le rendu et vérifie si possible avec notre argent présent dans la caisse*/
int valider_transaction(struct Caisse *caisse, int insere[NB_PIECES], int prix_centimes, int rendu[NB_PIECES]); /* Valide une vente et actualise la caisse*/
void rembourser_client(int insere[NB_PIECES]);/* Affiche les pieces rendues et remet le tableau a zero*/
void afficher_etat_caisse(const struct Caisse *caisse);/* Affiche le detail des pieces en stock et le total de la caisse*/

void afficher_caisse(const struct Caisse *caisse); /* Affiche le total de chaque pièce*/

#endif
