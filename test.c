#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura para armazenar a palavra e seu índice original
typedef struct {
    char word[11]; // Palavra (máximo 10 caracteres + \0)
    int original_index;
} WordInfo;

// Função para mesclar dois subarrays ordenados
void merge(WordInfo arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    // Cria arrays temporários
    WordInfo *L = (WordInfo *)malloc(n1 * sizeof(WordInfo));
    WordInfo *R = (WordInfo *)malloc(n2 * sizeof(WordInfo));

    if (L == NULL || R == NULL) {
        fprintf(stderr, "Erro de alocação de memória em merge.\n");
        exit(1);
    }

    // Copia os dados para os arrays temporários L[] e R[]
    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    // Mescla os arrays temporários de volta em arr[l..r]
    i = 0; // Índice inicial do primeiro subarray
    j = 0; // Índice inicial do segundo subarray
    k = l; // Índice inicial do subarray mesclado
    while (i < n1 && j < n2) {
        int lenL = strlen(L[i].word);
        int lenR = strlen(R[j].word);

        // Critério de ordenação: primeiro por tamanho, depois por índice original
        if (lenL < lenR) {
            arr[k] = L[i];
            i++;
        } else if (lenR < lenL) {
            arr[k] = R[j];
            j++;
        } else { // Comprimentos iguais, usa o índice original
            if (L[i].original_index < R[j].original_index) {
                arr[k] = L[i];
                i++;
            } else {
                arr[k] = R[j];
                j++;
            }
        }
        k++;
    }

    // Copia os elementos restantes de L[], se houver algum
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copia os elementos restantes de R[], se houver algum
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

// Função principal que implementa o Merge Sort
void mergeSort(WordInfo arr[], int l, int r) {
    if (l < r) {
        // Encontra o ponto médio para dividir o array em duas metades
        int m = l + (r - l) / 2;

        // Ordena a primeira e a segunda metade
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);

        // Mescla as metades ordenadas
        merge(arr, l, m, r);
    }
}

int main() {
    int n;
    scanf("%d", &n);

    WordInfo *words = (WordInfo *)malloc(n * sizeof(WordInfo));
    if (words == NULL) {
        fprintf(stderr, "Erro de alocação de memória.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        scanf("%s", words[i].word);
        words[i].original_index = i;
    }

    // Ordena o array de estruturas usando Merge Sort
    mergeSort(words, 0, n - 1);

    for (int i = 0; i < n; i++) {
        printf("%s\n", words[i].word);
    }

    free(words);

    return 0;
}