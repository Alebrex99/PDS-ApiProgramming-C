// C LANGUAGE

#include <stdio.h>
#include <stdlib.h>

int x = 42;        // x è un intero, vale 42, sta a un certo indirizzo
int* p = &x;       // p è un puntatore a int; contiene l'indirizzo di x
                   // & = "indirizzo di"


int main(void) {
    printf("%d\n", *p);  // *p = "il valore PUNTATO da p" → stampa 42 (dereferenziazione)
    *p = 100;               // scrivo nella cella puntata: ora x vale 100!
    printf("%d\n", x);


    // C: ALLOCAZIONE DINAMICA VS. STATICA
    int arr[10];           // array statico: dimensione fissa, allocato sullo stack
    int* arr2 = malloc(10 * sizeof *arr2); // array dinamico: dimensione variabile, allocato sull'heap
    
    int* m = malloc(5 * sizeof *m);  // chiedo memoria sull'heap
    if (m != NULL) {
        *(m + 4) = 100;                     // scrivo nella cella, posizione 4 (indice 4)
        printf("%d\n", *(m + 4));             // leggo dalla cella, posizione 4
        free(m);                             // la libero: OBBLIGATORIO
        m = NULL;                            // buona pratica: evita dangling
    }

    int* c = calloc(5, sizeof *c);  // calloc: alloca un numero di elementi specificato e azzerati
    if (c != NULL) {
        printf("%d\n", c[0]);               // leggo dalla cella, posizione 0
        free(c);                             // la libero: OBBLIGATORIO
        c = NULL;                            // buona pratica: evita dangling
    }

    int* r = realloc(arr2, 5 * sizeof *r); // realloc: alloca o ridimensiona un blocco di memoria. es. arr2 = 10 int, riallocato a 5 int


    return 0;
}