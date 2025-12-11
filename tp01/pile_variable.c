#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef int element_t;

// Le nombre de nouvelles case qui seront ajoutées
// dès que la pile sera pleine
#define PAS_ALLOCATION 5

// Une pile de taille variable
typedef struct {
    // un pointeur vers un tableau d'éléments
    element_t* tampon;
    // l'indice du dernier élément empilé
    int sommet;
    // la taille du tableau pile
    int taille;
} pile_variable_t;

int pile_variable_initialiser(pile_variable_t *pile);
int pile_variable_est_vide(const pile_variable_t *pile);
int pile_variable_empiler(pile_variable_t *pile, element_t element);
int pile_variable_depiler(pile_variable_t *pile, element_t *p_element);

/// Affiche les éléments contenus dans la pile
void pile_variable_afficher(const pile_variable_t *pile);

/// Detruit la pile
void pile_variable_detruire(pile_variable_t *pile);



int main(void) {
    pile_variable_t pile;

    pile_variable_initialiser(&pile);

    // Une pile initialisée doit être vide
    assert(pile_variable_est_vide(&pile));
    assert(pile_variable_empiler(&pile, 1) == 0);
    assert(pile_variable_empiler(&pile, 2) == 0);
    assert(pile_variable_empiler(&pile, 3) == 0);
    assert(pile_variable_empiler(&pile, 4) == 0);
    assert(pile_variable_empiler(&pile, 5) == 0);
    assert(pile_variable_empiler(&pile, 6) == 0);
    assert(pile_variable_empiler(&pile, 7) == 0);

    pile_variable_afficher(&pile);

    element_t e;
    assert(pile_variable_depiler(&pile, &e) == 0);
    assert(e == 7);
    assert(pile_variable_depiler(&pile, &e) == 0);
    assert(e == 6);
    assert(pile_variable_depiler(&pile, &e) == 0);
    assert(e == 5);
    assert(pile_variable_depiler(&pile, &e) == 0);
    assert(e == 4);
    assert(pile_variable_depiler(&pile, &e) == 0);
    assert(e == 3);
    assert(pile_variable_depiler(&pile, &e) == 0);
    assert(e == 2);
    assert(pile_variable_depiler(&pile, &e) == 0);
    assert(e == 1);

    assert(pile_variable_depiler(&pile, &e) == -1);

    assert(pile_variable_est_vide(&pile));

    pile_variable_detruire(&pile);
    return 0;
}


/********************************/
//////////////////////////////////

int pile_variable_initialiser(pile_variable_t *pile) {
    pile->taille=PAS_ALLOCATION;
    pile->sommet=-1;
    pile->tampon = malloc(pile->taille * sizeof(element_t));
    if(pile->tampon==NULL) {
        return -1;
    }
    return 0;
}

int pile_variable_est_vide(const pile_variable_t *pile) {
    if(pile->sommet==-1) {
        return -1;
    }
    return 0;
}

int pile_variable_empiler(pile_variable_t *pile, element_t element) {
    if(pile->sommet+1 >= pile->taille) {
        element_t* new_tampon = realloc(pile->tampon, (pile->taille+PAS_ALLOCATION)*sizeof(element_t));
        if(pile->tampon==NULL) return -1;
        pile->tampon = new_tampon;
        pile->taille = pile->taille+PAS_ALLOCATION;
    }
    pile->sommet=pile->sommet+1;
    pile->tampon[pile->sommet] = element;
    return 0;
}

int pile_variable_depiler(pile_variable_t *pile, element_t *p_element) {
    if(pile_variable_est_vide(pile)) {
        return -1;
    }

    if(pile->taille-pile->sommet>=PAS_ALLOCATION*2) {
        pile->tampon = realloc(pile->tampon, (pile->sommet+1)*sizeof(element_t));
        
        pile->taille = pile->sommet+PAS_ALLOCATION;
    }

    *p_element = pile->tampon[pile->sommet];
    pile->sommet=pile->sommet-1;

    return 0;
}


void pile_variable_afficher(const pile_variable_t *pile) {
    for(int i = 0; i<pile->sommet+1; i++) {
        printf("Emplacement %d: %d\n", i, pile->tampon[i]);
    }
    printf("Taille: %d\n", pile->taille);
}

void pile_variable_detruire(pile_variable_t *pile) {
    free(pile->tampon);
}