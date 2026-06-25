#include <stdio.h>
#include <stdlib.h>

struct info {
    int num;
    int pos;
};

void Merge(struct info* vet, int* cont, int inicio, int meio, int fim) {
    int i, j, k;
    int n1 = meio - inicio + 1;
    int n2 = fim - meio;

    struct info *esq = (struct info*)malloc(sizeof(struct info) * n1);
    struct info *dir = (struct info*)malloc(sizeof(struct info) * n2);

    for(i = 0; i < n1; i++) {
        esq[i] = vet[inicio + i];
    }

    for(j = 0; j < n2; j++) {
        dir[j] = vet[meio + 1 + j];
    }

    i = 0, j = 0, k = inicio;
    int contagemDireita = 0;

    while(i < n1 && j < n2) {
        if(esq[i].num <= dir[j].num) {
            cont[esq[i].pos] += contagemDireita;
            vet[k++] = esq[i++];
        } else {
            contagemDireita++;
            vet[k++] = dir[j++];
        }
    }

    while(i < n1) {
        cont[esq[i].pos] += contagemDireita;
        vet[k++] = esq[i++];
    }

    while(j < n2) {
        vet[k++] = dir[j++];
    }

    free(esq);
    free(dir);
}

void MergeSort(struct info* vet, int* cont, int inicio, int fim) {
    if(inicio < fim) {
        int meio = inicio + (fim - inicio) / 2;
        MergeSort(vet, cont, inicio, meio);
        MergeSort(vet, cont, meio + 1, fim);
        Merge(vet, cont, inicio, meio, fim);
    }
}


int* countSmaller(int* nums, int numsSize, int* returnSize) {
    *returnSize = numsSize;

    int* cont = (int*)calloc(numsSize, sizeof(int));
    struct info* vet = (struct info*)malloc(sizeof(struct info) * numsSize);

    for (int i = 0; i < numsSize; i++) {
        vet[i].num = nums[i];
        vet[i].pos = i;
    }

    MergeSort(vet, cont, 0, numsSize - 1);

    free(vet);
    return cont;
}

int main() {
    int vet[10] = {4, 5, 1, 7, 8, 9, 3, 6, 2, 1};
    int tam = sizeof(vet) / sizeof(vet[0]);
    int returnSize;

    printf("\n\nVetor Original:\n");
    for(int i = 0; i < tam; i++) {
        printf("%d ", vet[i]);
    }

    int* resposta = countSmaller(vet, tam, &returnSize);

    printf("\n\nContagem de numeros menores depois de cada numero:\n");
    for(int i = 0; i < tam; i++) {
        printf("%d ", resposta[i]);
    }

    printf("\n\n");
    return 0;
}
