#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- ESTRUTURA PARA ARMAZENAR AS PALAVRAS ---
// Essencial para o critério de desempate
typedef struct {
    char word[11];       // A palavra em si (máx 10 chars + \0)
    int original_index;  // A posição original na entrada
} WordInfo;

// --- VETOR DINÂMICO ADAPTADO PARA WordInfo ---
typedef struct {
    WordInfo *v;      // Ponteiro para os dados (agora WordInfo)
    size_t capacity;  // Capacidade total do vetor
    size_t size;      // Quantidade de elementos atualmente no vetor
} dynamic_array_t;

// Função para inicializar o vetor dinâmico
void dynamic_array_initialize(dynamic_array_t **arr) {
    *arr = malloc(sizeof(dynamic_array_t));
    if (*arr == NULL) {
        fprintf(stderr, "Falha ao alocar o vetor dinâmico.\n");
        exit(1);
    }
    (*arr)->capacity = 4; // Capacidade inicial padrão
    (*arr)->size = 0;
    (*arr)->v = malloc(sizeof(WordInfo) * (*arr)->capacity);
    if ((*arr)->v == NULL) {
        fprintf(stderr, "Falha ao alocar o vetor de dados interno.\n");
        free(*arr);
        exit(1);
    }
}

// Função para adicionar um elemento ao final do vetor (e redimensionar se necessário)
void dynamic_array_push_back(dynamic_array_t *arr, WordInfo value) {
    if (arr->size >= arr->capacity) {
        // Dobra a capacidade se o vetor estiver cheio
        arr->capacity *= 2;
        WordInfo *new_v = realloc(arr->v, sizeof(WordInfo) * arr->capacity);
        if (new_v == NULL) {
            fprintf(stderr, "Falha ao redimensionar o vetor.\n");
            exit(1);
        }
        arr->v = new_v;
    }
    arr->v[arr->size] = value;
    arr->size++;
}

// Função para liberar toda a memória do vetor dinâmico
void dynamic_array_free(dynamic_array_t *arr) {
    if (arr != NULL) {
        free(arr->v); // Libera o vetor de dados
        free(arr);    // Libera a estrutura do vetor dinâmico
    }
}

// --- ALGORITMO MERGE SORT ADAPTADO E CORRIGIDO ---

// Função para mesclar duas metades ordenadas
static void merge(WordInfo *v, WordInfo *v1, WordInfo *v2, size_t size_v1, size_t size_v2) {
    size_t i = 0, j = 0, k = 0;

    // Mescla v1 e v2 no vetor principal v
    while (j < size_v1 && k < size_v2) {
        int len1 = strlen(v1[j].word);
        int len2 = strlen(v2[k].word);

        // Critério de comparação: primeiro por tamanho, depois por índice original
        if (len1 < len2) {
            v[i++] = v1[j++];
        } else if (len2 < len1) {
            v[i++] = v2[k++];
        } else { // Tamanhos iguais, usa o índice original para desempate
            if (v1[j].original_index < v2[k].original_index) {
                v[i++] = v1[j++];
            } else {
                v[i++] = v2[k++];
            }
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

// Função principal do Merge Sort
void merge_sort(WordInfo *v, size_t size) {
    if (size <= 1) { // Condição de parada: um ou zero elementos já estão ordenados
        return;
    }

    size_t mid = size / 2;

    // Aloca espaço para os subvetores
    WordInfo *v1 = malloc(sizeof(WordInfo) * mid);
    WordInfo *v2 = malloc(sizeof(WordInfo) * (size - mid));
    if (v1 == NULL || v2 == NULL) {
        fprintf(stderr, "Falha ao alocar subvetores no merge_sort.\n");
        exit(1);
    }

    // Copia os elementos de v para os subvetores
    for (size_t i = 0; i < mid; i++) {
        v1[i] = v[i];
    }
    for (size_t i = mid; i < size; i++) {
        v2[i - mid] = v[i];
    }

    // Ordena recursivamente as duas metades
    merge_sort(v1, mid);
    merge_sort(v2, size - mid);

    // Faz a junção das duas metades ordenadas
    merge(v, v1, v2, mid, size - mid);

    // Libera o espaço alocado para os subvetores
    free(v1);
    free(v2);
}

// --- FUNÇÃO MAIN COMPLETA ---
int main() {
    dynamic_array_t *words_array;
    dynamic_array_initialize(&words_array);

    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        WordInfo new_word;
        scanf("%10s", new_word.word); // Lê a palavra
        new_word.original_index = i;   // Guarda o índice original
        dynamic_array_push_back(words_array, new_word);
    }

    // Chama o merge_sort para ordenar o vetor de palavras
    merge_sort(words_array->v, words_array->size);

    // Imprime o resultado ordenado
    for (size_t i = 0; i < words_array->size; i++) {
        printf("%s\n", words_array->v[i].word);
    }

    // Libera toda a memória alocada
    dynamic_array_free(words_array);

    return 0;
}