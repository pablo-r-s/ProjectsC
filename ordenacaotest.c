#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Funções merge e merge_sort fornecidas pelo usuário, adaptadas para int
// Protótipo da função merge
static void merge(int *v, int *v1, int *v2, size_t size_v1, size_t size_v2);

void merge_sort(int *v, size_t size) {
    size_t mid;
    if (size > 1) {
        mid = size / 2;

        int *v1 = malloc(sizeof(int) * mid);
        int *v2 = malloc(sizeof(int) * (size - mid));

        if (v1 == NULL || v2 == NULL) {
            fprintf(stderr, "Erro de alocação de memória nos subvetores.\n");
            exit(1);
        }

        for (size_t i = 0; i < mid; i++) {
            v1[i] = v[i];
        }
        for (size_t i = mid; i < size; i++) {
            v2[i - mid] = v[i];
        }

        merge_sort(v1, mid);
        merge_sort(v2, size - mid);

        // Chamada correta da função merge
        merge(v, v1, v2, mid, size - mid);

        free(v1);
        free(v2);
    }
}

// Implementação da função merge
static void merge(int *v, int *v1, int *v2, size_t size_v1, size_t size_v2) {
    size_t i = 0; // Índice para o vetor v
    size_t j = 0; // Índice para o vetor v1
    size_t k = 0; // Índice para o vetor v2

    // Mescla v1 e v2 no vetor principal v
    while (j < size_v1 && k < size_v2) {
        if (v1[j] <= v2[k]) {
            v[i++] = v1[j++];
        } else {
            v[i++] = v2[k++];
        }
    }

    // Copia os elementos restantes de v1, se houver
    while (j < size_v1) {
        v[i++] = v1[j++];
    }

    // Copia os elementos restantes de v2, se houver
    while (k < size_v2) {
        v[i++] = v2[k++];
    }
}

// Estrutura de vetor dinâmico para inteiros
typedef struct {
    int *v;             // vetor dinâmico
    size_t capacity;    // capacidade do vetor dinâmico
    size_t size;        // tamanho do vetor dinâmico
} dynamic_array_t;

// Inicializa o vetor dinâmico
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

// Adiciona um elemento ao final do vetor (e redimensiona se necessário)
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

// Libera a memória do vetor dinâmico
void dynamic_array_free(dynamic_array_t *arr) {
    if (arr != NULL) {
        free(arr->v);
        free(arr);
    }
}

int main() {
    dynamic_array_t *numbers_array;
    dynamic_array_initialize(&numbers_array);

    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        int num;
        scanf("%d", &num);
        dynamic_array_push_back(numbers_array, num);
    }

    // Ordena o array de números
    merge_sort(numbers_array->v, numbers_array->size);

    int distinct_count = 0;
    if (numbers_array->size > 0) {
        distinct_count = 1; // Pelo menos um número distinto se o array não estiver vazio
        for (size_t i = 1; i < numbers_array->size; i++) {
            if (numbers_array->v[i] != numbers_array->v[i-1]) {
                distinct_count++;
            }
        }
    }

    printf("%d\n", distinct_count);

    dynamic_array_free(numbers_array);

    return 0;
}
