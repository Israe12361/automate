%{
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
// Declaration fonctions AST
AST *nvNoeud(ASTType type, AST *gauche, AST *droite);
AST *nvAutomate(const char *nom);
AST *nvSymbole(const char *symbole);
AST *nvEtat(const char *etat);
AST *nvTransition(const char *src, const char *sym, const char *dest);
AST *nvVerifier(const char *automate, const char *chaine);
void ajouterSuivant(AST *noeud, AST *suivant);
void afficherAST(AST *noeud, int indent);
void libererAST(AST *noeud);

// Declaration fonctions semantiques
void init_automate(char *nom);
void ajouter_symbole(char *symbole);
void ajout_etat(char *etat);
void eta_initial(char *etat);
void ajouter_final(char *etat);
void ajouter_transition(char *src, char *sym, char *dest);
void verifier_automate();
int symbole_existe(char *symbole);
int etat_existe(char *etat);

extern int yylineno;
extern char *yytext;
extern FILE *yyin;

int yylex(void);
void yyerror(const char *msg);
// var globale pour l'AST
AST *racine_ast = NULL;
%}
%union {
    char *str;
    AST *noeud;
}
%token ALPHABET AUTOMATE ETATS INITIAL FINAUX TRANSITIONS VERIFIER
%token ACCOLADE_OUV ACCOLADE_FERM POINT_VIRGULE EGAL DEUX_POINTS FLECHE VIRGULE
%token <str>ID STRING

%type <noeud> program automate_decl contenu_automate
%type <noeud> alphabet_decl etats_decl initial_decl finaux_decl transitions_decl
%type <noeud> liste_symboles liste_etats liste_finaux liste_transitions transition
%type <noeud> verification
%start program

%%
program:
      automate_decl
      {
          racine_ast=nvNoeud(AST_PROGRAM,$1,NULL);
          $$=racine_ast;
      }
    | verification{
        racine_ast=nvNoeud(AST_PROGRAM,$1,NULL);
        $$=racine_ast;
     }
    | program automate_decl{
        ajouterSuivant($1->gauche,&2);
        $$=$1;

     }
    | program verification{
        ajouterSuivant($1->gauche,&2);
        $$=$1;

    }
    ;

automate_decl:
    AUTOMATE ID
    {
        init_automate($2);
    }
    ACCOLADE_OUV contenu_automate ACCOLADE_FERM
    {
        verifier_automate();
        AST *automate = nvAutomate($2);
        automate->gauche = $5;
        $$ = automate;
    }
    ;

contenu_automate:
    alphabet_decl etats_decl initial_decl finaux_decl transitions_decl{
        $1->suivant = $2;
        $2->suivant = $3;
        $3->suivant = $4;
        $4->suivant = $5;
        $$ = $1;
    }
    ;

alphabet_decl:
    ALPHABET EGAL ACCOLADE_OUV liste_symboles ACCOLADE_FERM POINT_VIRGULE{
       AST *alphabet = nvNoeud(AST_ALPHABET, $4, NULL);
        $$ = alphabet;
    }
    ;

liste_symboles:
    ID
    {
        ajouter_symbole($1);
        $$ = nvSymbole($1);
    }
    | liste_symboles VIRGULE ID
    {
        ajouter_symbole($3);
        AST *nouveau = nvSymbole($3);
        ajouterSuivant($1, nouveau);
        $$ = $1;
    }
    ;

etats_decl:
    ETATS EGAL ACCOLADE_OUV liste_etats ACCOLADE_FERM POINT_VIRGULE{
        AST *etats = nvNoeud(AST_ETATS, $4, NULL);
        $$ = etats;
    }
    ;

liste_etats:
    ID
    {
        ajouter_etat($1);
        $$ = nvEtat($1);
    }
    | liste_etats VIRGULE ID
    {
        ajouter_etat($3);
        AST *nouveau = nvEtat($3);
        ajouterSuivant($1, nouveau);
        $$ = $1;
    }
    ;

initial_decl:
    INITIAL EGAL ID POINT_VIRGULE
    {
        set_initial($3);
        AST *initial = nvNoeud(AST_INITIAL, NULL, NULL);
        initial->nom = (char*)malloc(strlen($3) + 1);
        strcpy(initial->nom, $3);
        $$ = initial;
    }
    ;

finaux_decl:
    FINAUX EGAL ACCOLADE_OUV liste_finaux ACCOLADE_FERM POINT_VIRGULE{
     AST *finaux = nvNoeud(AST_FINAUX, $4, NULL);
        $$ = finaux;
    }
    ;
liste_finaux:
    ID
    {
        ajouter_final($1);
        $$ = nvEtat($1);
    }
    | liste_finaux VIRGULE ID
    {
        ajouter_final($3);
        AST *nouveau = nvEtat($3);
        ajouterSuivant($1, nouveau);
        $$ = $1;
    }
    ;

transitions_decl:
    TRANSITIONS EGAL ACCOLADE_OUV liste_transitions ACCOLADE_FERM POINT_VIRGULE{
    AST *transitions = nvNoeud(AST_TRANSITIONS, $4, NULL);
        $$ = transitions;
    }
    ;

liste_transitions:
    transition{
    $$ = $1;
    }
    | liste_transitions transition{
    ajouterSuivant($1, $2);
    $$ = $1;
    }
    ;

transition:
    ID DEUX_POINTS ID FLECHE ID POINT_VIRGULE
    {
        ajouter_transition($1, $3, $5);
        $$ = nvTransition($1, $3, $5);
    }
    ;

verification:
    VERIFIER ID STRING POINT_VIRGULE
    {
        printf("Verification de la chaine %s sur l'automate %s\n", $3, $2);
         $$ = nvVerifier($2, $3);
    }
    ;

%%
void yyerror(const char *msg) {
    fprintf(stderr,
            "Erreur syntaxique ligne %d : %s\n",
            yylineno,
            msg);
}

int main() {
FILE *file = fopen("code.a","r");
if (!file) {
perror("Erreur ouverture fichier");
return 1;
}
yyin = file;
yyparse();
if (racine_ast) {
        printf("\n=== Arbre de Syntaxe Abstraite (AST) ===\n");
        afficherAST(racine_ast, 0);

        // Liberer la mémoire
        libererAST(racine_ast);
    }
fclose(file);
return 0;
}
