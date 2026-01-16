#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef enum {
    AST_PROGRAM,
    AST_AUTOMATE,
    AST_ALPHABET,
    AST_ETATS,
    AST_INITIAL,
    AST_FINAUX,
    AST_TRANSITIONS,
    AST_TRANSITION,
    AST_SYMBOLE,
    AST_ETAT,
    AST_VERIFIER
} ASTType;
typedef struct AST {
    ASTType type;
    struct AST *gauche;
    struct AST *droite;
    struct AST *suivant;
    char *nom;
    char *valeur;
    char *valeur2;
} AST;
AST *nvNoeud(ASTType type, AST *gauche, AST *droite)
{
    AST *n = malloc(sizeof(AST));
    n->type = type;
    n->gauche = gauche;
    n->droite = droite;
    n->suivant = NULL;
    n->nom = NULL;
    n->valeur = NULL;
    n->valeur2 = NULL;
    return n;
}
AST *nvAutomate(const char *nom)
{
    AST *n = nvNoeud(AST_AUTOMATE, NULL, NULL);
    n->nom = (char*)malloc(strlen(nom) + 1);
    strcpy(n->nom, nom);
    return n;
}
AST *nvSymbole(const char *symbole)
{
    AST *n = nvNoeud(AST_SYMBOLE, NULL, NULL);
    n->nom = (char*)malloc(strlen(symbole) + 1);
    strcpy(n->nom, symbole);
    return n;
}
AST *nvEtat(const char *etat)
{
    AST *n = nvNoeud(AST_ETAT, NULL, NULL);
    n->nom = (char*)malloc(strlen(etat) + 1);
    strcpy(n->nom, etat);
    return n;
}
AST *nvTransition(const char *src, const char *sym, const char *dest)
{
    AST *n = nvNoeud(AST_TRANSITION, NULL, NULL);

    n->nom = (char*)malloc(strlen(src) + 1);
    strcpy(n->nom, src);

    n->valeur = (char*)malloc(strlen(sym) + 1);
    strcpy(n->valeur, sym);

    n->valeur2 = (char*)malloc(strlen(dest) + 1);
    strcpy(n->valeur2, dest);

    return n;
}
AST *nvVerifier(const char *automate, const char *chaine)
{
    AST *n = nvNoeud(AST_VERIFIER, NULL, NULL);

    n->nom = (char*)malloc(strlen(automate) + 1);
    strcpy(n->nom, automate);

    n->valeur = (char*)malloc(strlen(chaine) + 1);
    strcpy(n->valeur, chaine);

    return n;
}
void ajouterSuivant(AST *noeud, AST *suivant){
    if (!noeud) return;
    AST *dernier = noeud;
    while (dernier->suivant) {
        dernier = dernier->suivant;
    }
    dernier->suivant = suivant;
}
void afficherAST(AST *noeud, int indent){
    if (!noeud)
        return;
    for (int i = 0; i < indent; i++)
        printf("|   ");
    switch (noeud->type)
    {
    case AST_PROGRAM:
        printf("PROGRAM\n");
        break;
    case AST_AUTOMATE:
        printf("AUTOMATE(%s)\n", noeud->nom);
        break;
    case AST_ALPHABET:
        printf("ALPHABET\n");
        break;
    case AST_ETATS:
        printf("ETATS\n");
        break;
    case AST_INITIAL:
        printf("INITIAL(%s)\n", noeud->nom);
        break;
    case AST_FINAUX:
        printf("FINAUX\n");
        break;
    case AST_TRANSITIONS:
        printf("TRANSITIONS\n");
        break;
    case AST_TRANSITION:
        printf("TRANSITION(%s --%s--> %s)\n", noeud->nom, noeud->valeur, noeud->valeur2);
        break;
    case AST_SYMBOLE:
        printf("SYMBOLE(%s)\n", noeud->nom);
        break;
    case AST_ETAT:
        printf("ETAT(%s)\n", noeud->nom);
        break;
    case AST_VERIFIER:
        printf("VERIFIER(automate=%s, chaine=%s)\n", noeud->nom, noeud->valeur);
        break;
    }
    if (noeud->gauche)
    {
        for (int i = 0; i < indent; i++)
            printf("|   ");
        printf("|--- gauche:\n");
        afficherAST(noeud->gauche, indent + 1);
    }
    if (noeud->droite)
    {
        for (int i = 0; i < indent; i++)
            printf("|   ");
        printf("|--- droite:\n");
        afficherAST(noeud->droite, indent + 1);
    }
    if (noeud->suivant)
    {
        afficherAST(noeud->suivant, indent);
    }
}
void libererAST(AST *noeud){
    if (!noeud)
        return;

    libererAST(noeud->gauche);
    libererAST(noeud->droite);
    libererAST(noeud->suivant);

    if (noeud->nom)
        free(noeud->nom);
    if (noeud->valeur)
        free(noeud->valeur);
    if (noeud->valeur2)
        free(noeud->valeur2);

    free(noeud);
}
