#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#define max_elem 100
typedef struct{
char *symb[max_elem];
int nb_symb;
}alphabet;
typedef struct {
char *etat[max_elem];
int nb_etats;
}etat;
typedef struct {
char *source;
char *symbole;
char *destination;
}transition;
typedef struct {
    char *nom;
    alphabet alphabet;
    etat etats;
    char *etat_initial;
    char *etats_finaux[max_elem];
    int nb_finaux;
    transition transitions[max_elem];
    int nb_transitions;
}Automate;
Automate automate_courant;
int erreurs_semantiques = 0;
void init_automate(char *nom){
printf("\n Debut de l'analyse de l'automate '%s' \n", nom);
automate_courant.nom = strdup(nom);
    automate_courant.alphabet.nb_symb = 0;
    automate_courant.etats.nb_etats = 0;
    automate_courant.etat_initial = NULL;
    automate_courant.nb_finaux = 0;
    automate_courant.nb_transitions = 0;
    erreurs_semantiques = 0;
}
void ajouter_symbole(char *symbole){
if (automate_courant.alphabet.nb_symb >= max_elem) {
        fprintf(stderr, "Erreur: Trop de symboles dans l'alphabet\n");//table des symboles est deja pleine
        return;
    }
//verification si le symbole existe deja
for (int i = 0; i < automate_courant.alphabet.nb_symb; i++) {
        if (strcmp(automate_courant.alphabet.symb[i], symbole) == 0) {
            fprintf(stderr, "Erreur semantique: Symbole '%s' declare en double\n", symbole);
            erreurs_semantiques++;
            return;
        }
    }
automate_courant.alphabet.symb[automate_courant.alphabet.nb_symb] = strdup(symbole);
automate_courant.alphabet.nb_symb++;
printf("  Symbole ajouté: %s\n", symbole);
}
// ajout d'un etat
void ajout_etat(char *etat){
if(automate_courant.etats.nb_etats >=max_elem){
    fprintf(stderr, "Erreur: Trop d'états\n");
        return;
}
// verifier si l'etat existe deja
for (int i = 0; i < automate_courant.etats.nb_etats; i++) {
        if (strcmp(automate_courant.etats.etat[i], etat) == 0) {
            fprintf(stderr, "Erreur semantique: etat '%s' declare en double\n", etat);
            erreurs_semantiques++;
            return;
        }
    }
    strcpy(automate_courant.etats.etat[automate_courant.etats.nb_etats],etat);
    automate_courant.etats.nb_etats++;
    printf("  État ajouté: %s\n", etat);
}
// etat initial
void etat_initial(char *etat) {
    strcpy(etat,automate_courant.etat_initial);
    printf("  etat initial: %s\n", etat);
}
void ajouter_final(char *etat) {
    if (automate_courant.nb_finaux >= max_elem) {
        fprintf(stderr, "Erreur: Trop d'etats finaux\n");
        return;
    }
    strcpy(etat,automate_courant.etats_finaux[automate_courant.nb_finaux]);
    automate_courant.nb_finaux++;
    printf("  etat final ajoute: %s\n", etat);
}
// ajout transition
void ajouter_transition(char *src, char *sym, char *dest) {
    if (automate_courant.nb_transitions >= max_elem) {
        fprintf(stderr, "Erreur: Trop de transitions\n");
        return;
    }

    transition *t = &automate_courant.transitions[automate_courant.nb_transitions];
    t->source = strdup(src);
    t->symbole = strdup(sym);
    t->destination = strdup(dest);
    automate_courant.nb_transitions++;
    printf("  Transition ajoutee: %s --%s--> %s\n", src, sym, dest);
}
int symbole_existe(char *symbole) {
    for (int i = 0; i < automate_courant.alphabet.nb_symb; i++) {
        if (strcmp(automate_courant.alphabet.symb[i], symbole) == 0)
            return 1;
    }
    return 0;
}
int etat_existe(char *etat) {
    for (int i = 0; i < automate_courant.etats.nb_etats; i++) {
        if (strcmp(automate_courant.etats.etat[i], etat) == 0)
            return 1;
    }
    return 0;
}
void verifier_automate(){
printf("=> Analyse semantique\n");
// verifier si l'alphabet n'est pas vide
if (automate_courant.alphabet.nb_symb == 0) {
        fprintf(stderr, "Erreur semantique: L'alphabet est vide\n");
        erreurs_semantiques++;
    }
// verifier l'existence d'au moins un etat
if (automate_courant.etats.nb_etats == 0) {
        fprintf(stderr, "Erreur semantique: Aucun etat declare\n");
        erreurs_semantiques++;
    }
//verifier que l'etat initial existe
if (automate_courant.etat_initial == NULL) {
        fprintf(stderr, "Erreur semantique: Aucun etat initial defini\n");
        erreurs_semantiques++;
    } else if (!etat_existe(automate_courant.etat_initial)) {
        fprintf(stderr, "Erreur semantique: etat initial '%s' non declare dans les etats\n",
                automate_courant.etat_initial);
        erreurs_semantiques++;
    }
//verifier que les etats finaux existent
if (automate_courant.nb_finaux == 0) {
        fprintf(stderr, " Aucun état final defini\n");
    }
for (int i = 0; i < automate_courant.nb_finaux; i++) {
        if (!etat_existe(automate_courant.etats_finaux[i])) {
            fprintf(stderr, "Erreur semantique: etat final '%s' non declare dans les etats\n",
                    automate_courant.etats_finaux[i]);
            erreurs_semantiques++;
        }
    }
// verifier les transitions
for (int i = 0; i < automate_courant.nb_transitions; i++) {
        transition t = automate_courant.transitions[i];

        if (!etat_existe(t.source)) {
            fprintf(stderr, "Erreur semantique transition %d: etat source '%s' non declare\n",
                    i+1, t.source);
            erreurs_semantiques++;
        }

        if (!symbole_existe(t.symbole)) {
            fprintf(stderr, "Erreur semantique transition %d: Symbole '%s' n'appartient pas a l'alphabet\n",
                    i+1, t.symbole);
            erreurs_semantiques++;
        }

        if (!etat_existe(t.destination)) {
            fprintf(stderr, "Erreur semantique transition %d: etat destination '%s' non declare\n",
                    i+1, t.destination);
            erreurs_semantiques++;
        }
    }
}

