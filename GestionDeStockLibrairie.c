#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LIVRES 50
#define MAX_TAILLE 100

typedef struct
{
    char *titre;
    char *auteur;
    float prix;
    int stock;
} Livre;

void enMinuscule(char *str)
{
    while (*str)
    {
        *str = tolower(*str);
        str++;
    }
}

void ajouterLivre(Livre *biblio, int i)
{
    biblio[i].titre = malloc(MAX_TAILLE * sizeof(char));
    biblio[i].auteur = malloc(MAX_TAILLE * sizeof(char));

    if (!biblio[i].titre || !biblio[i].auteur)
    {
        printf("Erreur d’allocation memoire !\n");
        exit(1);
    }

    getchar();

    printf("Titre du livre : ");
    gets(biblio[i].titre);
    enMinuscule(biblio[i].titre);

    printf("Auteur du livre : ");
    gets(biblio[i].auteur);
    enMinuscule(biblio[i].auteur);

    printf("Prix du livre (Euro) : ");
    scanf("%f", &biblio[i].prix);

    printf("Quantite en stock : ");
    scanf("%d", &biblio[i].stock);

    printf("Livre ajoute avec succes !\n");
}

void afficherLivres(Livre *biblio, int nbLivres)
{
    if (nbLivres == 0)
    {
        printf("Aucun livre en stock.\n");
        return;
    }
    for (int i = 0; i < nbLivres; i++)
    {
        printf("%d) %s | %s | %.2f Euro | %d exemplaires\n",
               i + 1, biblio[i].titre, biblio[i].auteur,
               biblio[i].prix, biblio[i].stock);
    }
}

int rechercherLivre(Livre *biblio, int nbLivres, char *nom)
{
    for (int i = 0; i < nbLivres; i++)
    {
        if (strcmp(biblio[i].titre, nom) == 0)
            return i;
    }
    return -1;
}

void modifierQuantite(Livre *biblio, int nbLivres, char *nom, int nouvelleQte)
{
    int i = rechercherLivre(biblio, nbLivres, nom);
    if (i != -1)
    {
        biblio[i].stock = nouvelleQte;
        printf("Quantite mise a jour.\n");
    }
    else
    {
        printf("Livre introuvable.\n");
    }
}

void supprimerLivre(Livre *biblio, int *nbLivres, char *nom)
{
    int i = rechercherLivre(biblio, *nbLivres, nom);
    if (i != -1)
    {
        free(biblio[i].titre);
        free(biblio[i].auteur);
        for (int j = i; j < *nbLivres - 1; j++)
        {
            biblio[j] = biblio[j + 1];
        }
        (*nbLivres)--;
        printf("Livre supprime avec succes.\n");
    }
    else
    {
        printf("Livre introuvable.\n");
    }
}

void libererMemoire(Livre *biblio, int nbLivres)
{
    for (int i = 0; i < nbLivres; i++)
    {
        free(biblio[i].titre);
        free(biblio[i].auteur);
    }
}

void afficherTotalLivres(Livre *biblio, int nbLivres)
{
    int total = 0;
    for (int i = 0; i < nbLivres; i++)
    {
        total += biblio[i].stock;
    }
    printf("Nombre total de livres en stock : %d\n", total);
}

int main()
{
    Livre biblio[MAX_LIVRES];
    int nbLivres = 0;
    int choix;
    char nom[MAX_TAILLE];
    int nouvelleQte;

    while (1)
    {
        printf("\n===  Menu  ===\n");
        printf("1. Ajouter un livre\n");
        printf("2. Afficher tous les livres\n");
        printf("3. Rechercher un livre\n");
        printf("4. Modifier la quantite\n");
        printf("5. Supprimer un livre\n");
        printf("6. Afficher le nombre total de livres en stock\n");
        printf("7. Quitter\n");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
            if (nbLivres < MAX_LIVRES)
            {
                ajouterLivre(biblio, nbLivres);
                nbLivres++;
            }
            else
            {
                printf("Stock plein !\n");
            }
            break;
        case 2:
            afficherLivres(biblio, nbLivres);
            break;
        case 3:
            getchar();
            printf("Titre du livre a rechercher : ");
            gets(nom);
            enMinuscule(nom);
            {
                int i = rechercherLivre(biblio, nbLivres, nom);
                if (i != -1)
                {
                    printf("%s | %s | %.2f Euro | %d exemplaires\n",
                           biblio[i].titre, biblio[i].auteur,
                           biblio[i].prix, biblio[i].stock);
                }
                else
                {
                    printf("Livre introuvable.\n");
                }
            }
            break;
        case 4:
            getchar();
            printf("Titre du livre a modifier : ");
            gets(nom);
            enMinuscule(nom);
            printf("Nouvelle quantite : ");
            scanf("%d", &nouvelleQte);
            modifierQuantite(biblio, nbLivres, nom, nouvelleQte);
            break;
        case 5:
            getchar();
            printf("Titre du livre a supprimer : ");
            gets(nom);
            enMinuscule(nom);
            supprimerLivre(biblio, &nbLivres, nom);
            break;
        case 6:
            libererMemoire(biblio, nbLivres);
            printf("Au revoir !\n");
            exit(0);
        default:
            printf("Choix invalide.\n");
        }
    }
    return 0;
}
