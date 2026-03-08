#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *v;             // vetor dinâmico
    size_t capacity;    // capacidade do vetor dinâmico
    size_t size;        // tamanho do vetor dinâmico
} dynamic_array_t;

void dynamic_array_initialize(dynamic_array_t **arr) {
    *arr = malloc(sizeof(dynamic_array_t));
    if (*arr == NULL) {
        fprintf(stderr, "Falha ao alocar o vetor dinâmico.\n");
        exit(1);
    }
    (*arr)->capacity = 4;
    (*arr)->size = 0;
    (*arr)->v = malloc(sizeof(int) * (*arr)->capacity);
    if ((*arr)->v == NULL) {
        fprintf(stderr, "Falha ao alocar o vetor de dados interno.\n");
        free(*arr);
        exit(1);
    }
}

void dynamic_array_push_back(dynamic_array_t *arr, int value) {
    if (arr->size >= arr->capacity) {
        arr->capacity *= 2;
        int *new_v = realloc(arr->v, sizeof(int) * arr->capacity);
        if (new_v == NULL) {
            fprintf(stderr, "Falha ao redimensionar o vetor.\n");
            exit(1);
        }
        arr->v = new_v;
    }
    arr->v[arr->size] = value;
    arr->size++;
}

void dynamic_array_free(dynamic_array_t *arr) {
    if (arr != NULL) {
        free(arr->v);
        free(arr);
    }
}

static void merge(int *v, int *v1, int *v2, size_t size) {

    size_t size_v1 = size / 2;
    size_t size_v2 = size - size_v1;
    size_t i = 0;
    size_t j = 0;
    size_t k = 0;

    /** Enquanto não chegar ao fim da primeira
     *  e da segunda metade **/
    for (i = 0; j < size_v1 && k < size_v2; i++) {
        /* Se o elemento da primeira metade
         * é menor ou igual ao da segunda metade,
         * insira-o no vetor resultado
         */
        if (v1[j] <= v2[k]) {
            v[i] = v1[j++];
        }
        /* Caso contrário, insira o elemento da
         * segunda metade no vetor resultado */
        else {
            v[i] = v2[k++];
        }
    }

    /** Se ainda  restam elementos na primeira partição **/
    while (j < size_v1) {
        /* Copiamos os elementos para o vetor resultado */
        v[i++] = v1[j++];
    }
    /** Se ainda  restam elementos na segunda partição **/
    while (k < size_v2) {
        /* Copiamos os elementos para o vetor resultado */
        v[i++] = v2[k++];
    }
}

void merge_sort(int *v, size_t size) {
    size_t mid;
    if (size > 1) {
        mid = size / 2;
        /* aloca espaço para os subvetores */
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
        /* Faz a junção das duas metades */
        merge(v, v1, v2, size);
        /* Libera o espaço alocado */
        free(v1);
        free(v2);
    }
}

int main(){
    dynamic_array_t *numbers;
    dynamic_array_initialize(&numbers);

    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int num;
        scanf("%d", &num);
        dynamic_array_push_back(numbers,num);
    }

    merge_sort(numbers->v,numbers->size);

    int count=0;
    if(numbers->size > 0){
        count = 1;
        for(size_t i=0 ; i < numbers->size ; i++){
            if(numbers->v[i]!= numbers-> v[i-1]){
                count++;
            }
        }
    }

    printf("%d\n",count);

    dynamic_array_free(numbers);

return 0;
}