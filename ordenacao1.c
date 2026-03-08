#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void merge(int *v, int *v1, int *v2, size_t size) {

    size_t size_v1 = size / 2;
    size_t size_v2 = size - size_v1;
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;
/** Enquanto n~ao chegar ao fim da primeira
* e da segunda metade **/
    for (i = 0; j < size_v1 && k < size_v2; i++) {
/* Se o elemento da primeira metade
 * ´e menor ou igual ao da segunda metade,
 * insira-o no vetor resultado
 */
        if (v1[j] <= v2[k]) {
            v[i] = v1[j++];
        }
 /* Caso contr´ario, insira o elemento da
 * segunda metade no vetor resultado */
        else {
            v[i] = v2[k++];
        }
    }
 /** Se ainda restam elementos na primeira parti¸c~ao **/
    while (j < size_v1) {
/* Copiamos os elementos para o vetor resultado */
        v[i++] = v1[j++];
    }
/** Se ainda restam elementos na segunda parti¸c~ao **/
    while (k < size_v2) {
    /* Copiamos os elementos para o vetor resultado */
    v[i++] = v2[k++];
    }
}

void merge_sort(int *v, size_t size) {
    size_t mid;
    if (size > 1) {
        mid = size / 2;
 /* aloca espa¸co para os subvetores */
    int *v1 = malloc(sizeof(int) * mid);
    int *v2 = malloc(sizeof(int) * (size - mid));
 /* Copia os elementos de v para os subvetores */
    int i;
    for (i = 0; i < mid; i++) {
        v1[i] = v[i];
    }
    for (i = mid; i < size; i++) {
        v2[i - mid] = v[i];
    }
/* Ordena recursivamente a primeira metade */
    merge_sort(v1, mid);
/* Ordena recursivamente a segunda metade */
    merge_sort(v2, size - mid);
/* Faz a jun¸c~ao das duas metades */
    merge(v, v1, v2, size);
/* Libera o espa¸co alocado */
    free(v1);
    free(v2);
    }
}

typedef struct {
int *v; // vetor din^amico
size_t capacity; // capacidade do vetor din~amico
size_t size; // tamanho do vetor din^amico
} dynamic_array_t;

 void dynamic_array_initialize(dynamic_array_t **arr) {
/*** Utilizamos uma capacidade de 4 por padr~ao na cria¸c~ao
* do vetor din^amico
*/
(*arr) = malloc(sizeof(dynamic_array_t));
(*arr)->capacity = 4;
(*arr)->size = 0;
(*arr)->v = malloc(sizeof(int) * 4);
}

int main(){
}