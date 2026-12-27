/* Responsable BRACHETTO BARBUSE Nolann*/

#include <stdio.h>
#include <stdlib.h>
#include "boissons.h"
#include "caisse.h"
#include "stats.h"
#include "Coffee.h"

int main()
{
    int choix,choix2;

    struct Boisson catalogue[NB_BOISSONS];
    init_catalogue(catalogue);

    struct Caisse caisse;
    init_caisse(&caisse);

    int tab[7][5];
    int j = 0;
    init_tab(tab);
    const char *jours[7] = {"Lundi", "Mardi", "Mercredi", "Jeudi",
                            "Vendredi", "Samedi", "Dimanche"};

    do{
        int piece = 0, qte = 0, num = 0, i = 0, total = 0, annule = 0;
        int insere[NB_PIECES] = {0};
        int rendu[NB_PIECES] = {0};

        printf("Etat de la caisse\n");
        afficher_caisse(&caisse);

        int totalEnCaisse = total_caisse(&caisse);
        printf("Total : %d,%02d EUR   |   Jour : %s\n",totalEnCaisse / 100, totalEnCaisse % 100, jours[j]);

        printf("\n\n");
        affichagePR();
        printf("Entrer votre choix :");
        scanf("%d",&choix);

        switch(choix){

            case 1:
                printf("\n==========================================\n\n");
                if(afficher_menu(catalogue) != 1)
                {
                    printf("    Revenez plus tard\n\n");
                    printf("==========================================\n\n");
                    break;
                }


                printf("Numero de la boisson : ");
                if (scanf("%d", &num) != 1) break;
                i = num - 1;
                if (!est_disponible(catalogue, i)) {
                    printf("Boisson indisponible\n");
                    break;
                }

                while (total < catalogue[i].prix) {
                    printf("\nReste %d centimes. Inserez une piece (0 pour annuler) : ",
                           catalogue[i].prix - total);
                    if (scanf("%d", &piece) != 1 || piece == 0) {
                        annule = 1;
                        break;
                    }
                    if (est_piece_valide(piece)) {
                        insere[index_piece(piece)]++;
                        total += piece;
                    } else {
                        printf("\nPiece refusee\n");
                    }
                }
                if (annule) {
                    rembourser_client(insere);
                    break;
                }

                if (valider_transaction(&caisse, insere, catalogue[i].prix, rendu)) {
                    retirer_boisson(catalogue, i);
                    enregistrer(tab, j, i);
                    printf("Voici votre %s\n", catalogue[i].nom);
                    if (total > catalogue[i].prix) {
                        printf("Votre monnaie :\n");
                        rembourser_client(rendu);
                    }
                } else {
                    printf("Impossible de rendre la monnaie, vente annulee\n");
                    rembourser_client(insere);
                }

                printf("\n==========================================\n\n");
                break;

            case 2: /* Ajouter une ou des pieces */
                affichagePiece();

                printf("Valeur de la piece en centimes (200, 100, 50, 20, 10, 5) : ");
                if (scanf("%d", &piece) != 1) break;
                printf("Combien de pieces ? : ");
                if (scanf("%d", &qte) != 1) break;

                if (ajouter_pieces(&caisse, piece, qte)) {
                    int total = total_caisse(&caisse);
                    printf("\n  Ajout reussi. Total en caisse : %d,%02d EUR\n\n", total / 100, total % 100);
                    printf("==========================================\n\n");
                } else {
                    printf("Piece ou quantite invalide\n\n");
                    printf("==========================================\n\n");
                }

                break;


            case 3: /* Ajouter une ou des boissons */

                afficher_stocks(catalogue);

                printf("\nNumero de la boisson : ");
                if (scanf("%d", &num) != 1)
                    break;
                printf("Quantite a ajouter : ");
                if (scanf("%d", &qte) != 1)
                    break;

                if (ajouter_stock(catalogue, num - 1, qte)) {
                    printf("           -- Stock mis a jour --\n\n");
                } else {
                    printf("           -- Numero invalide ou stock maximum depasse --\n\n");
                }

                afficher_stocks(catalogue);
                break;


            case 4:
                do {
                    printf("\n==========================================\n\n");
                    printf("   -- Statistiques (%s) --\n\n", jours[j]);
                    printf("    1-      |   Bilan du jour\n");
                    printf("    2-      |   Bilan de la semaine\n");
                    printf("    3-      |   Passer au jour suivant\n");
                    printf("    4-      |   Retour\n\n");
                    printf("==========================================\n\n");
                    printf("Votre choix : ");

                    if (scanf("%d", &choix2) != 1) {
                        printf("Erreur de saisie\n");
                        scanf("%*s");
                        choix2 = 0;
                        continue;
                    }

                    switch (choix2) {
                        case 1:
                            bilan_jour(catalogue, tab, j);
                            break;

                        case 2:
                            bilan_semaine(catalogue, tab);
                            break;

                        case 3:
                            jour_suivant(catalogue, tab, &j);
                            break;

                        case 4:
                            break;

                        default: printf("Valeur impossible\n");
                    }
                } while (choix2 != 4);
                break;

            case 5:
                break;

            default:
                printf("Valeur impossible, merci de recommencer\n\n");
                break;

                }
    }while(choix != 5);
    printf("Bonne journée, au plaisir de vous revoir :D\n\n");
    return 0;
}
