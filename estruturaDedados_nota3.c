/*
 * estruturaDedados_nota3.c
 * 
 * 
 *CENÁRIO 1 - ÁREA: SAÚDE - Um hospital deseja organizar os prontuários de 3500 pacientes por número de identificação inteiro, para facilitar o acesso durante triagens. 
 *Os prontuários estão em um vetor de inteiros, e a ordenação deve ser eficiente mesmo com grandes volumes de dados. O número de identificação dos pacientes deve ser informado em tempo de execução
 *pelo usuário, não deve permitir valores repetidos e devem ser validados para que valores <= 0 não sejam aceitos. Implemente um programa em C para ordenar os códigos dos prontuários utilizando o algoritmo
 *Merge Sort e exiba o resultado.
 */

/*
================================================================================
SISTEMA DE ORDENAÇÃO DE PRONTUÁRIOS HOSPITALARES
Disciplina: Estruturas de Dados

Descrição: Programa que ordena 3500 prontuários de pacientes por número de
           identificação utilizando o algoritmo Merge Sort.
================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declaração das funções
void lerProntuarios(int arr[], int tamanho, int indice);

int numeroJaExiste(int arr[], int inicio, int fim, int numero);

void gerarNumerosAleatorios(int arr[], int tamanho, int indice, int min, int max);

void merge(int arr[], int esq, int meio, int dir);

void copiarArray(int origem[], int destino[], int indiceOrigem, int indiceDestino, int tamanho);

void juntarArrays(int arr[], int L[], int R[], int n1, int n2, int k, int i, int j);

void copiarRestante(int destino[], int origem[], int k, int i, int tamanho);

void mergeSort(int arr[], int esq, int dir);

void exibirProntuarios(int arr[], int indice, int tamanho, int contador);

// Função para ler e validar os números dos prontuários
void lerProntuarios(int arr[], int tamanho, int indice) {
    if (indice >= tamanho) {
        return;
    }
    
    int numero;
    printf("Prontuário %d: ", indice + 1);
    
    if (scanf("%d", &numero) != 1) {
        while (getchar() != '\n');
        printf("Entrada inválida! Digite um número inteiro.\n");
        lerProntuarios(arr, tamanho, indice);
        return;
    }
    
    if (numero <= 0) {
        printf("Número inválido! Deve ser maior que 0.\n");
        lerProntuarios(arr, tamanho, indice);
        return;
    }
    
    if (numeroJaExiste(arr, 0, indice, numero)) {
        printf("Número repetido! Digite um número diferente.\n");
        lerProntuarios(arr, tamanho, indice);
        return;
    }
    
    arr[indice] = numero;
    lerProntuarios(arr, tamanho, indice + 1);
}

// Função para verificar se o número já existe
int numeroJaExiste(int arr[], int inicio, int fim, int numero) {
    if (inicio >= fim) {
        return 0;
    }
    
    if (arr[inicio] == numero) {
        return 1;
    }
    
    return numeroJaExiste(arr, inicio + 1, fim, numero);
}

// Função para gerar números aleatórios únicos
void gerarNumerosAleatorios(int arr[], int tamanho, int indice, int min, int max) {
    if (indice >= tamanho) {
        return;
    }
    
    int numero;
    do {
        numero = min + rand() % (max - min + 1);
    } while (numeroJaExiste(arr, 0, indice, numero));
    
    arr[indice] = numero;
    gerarNumerosAleatorios(arr, tamanho, indice + 1, min, max);
}

// Função que junta dois pedaços já organizados
/*
================================================================================
FUNÇÃO: merge
Descrição: Função auxiliar que COMBINA dois sub-vetores ordenados em um único
           vetor ordenado. 
           
Como funciona:
- Recebe dois "pedaços" do vetor que já estão ordenados
- Compara elemento por elemento e vai colocando em ordem
- É como juntar duas filas ordenadas em uma fila só, mantendo a ordem

Parâmetros:
- arr[]: vetor principal que está sendo ordenado
- esq: índice inicial do primeiro sub-vetor(esquerda)
- meio: índice final do primeiro sub-vetor
- dir: índice final do segundo sub-vetor(direita)
================================================================================
*/
void merge(int arr[], int esq, int meio, int dir) {
    int n1 = meio - esq + 1;
    int n2 = dir - meio;
    
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    
    copiarArray(arr, L, esq, 0, n1);
    copiarArray(arr, R, meio + 1, 0, n2);
    juntarArrays(arr, L, R, n1, n2, esq, 0, 0);
    
    free(L);
    free(R);
}

// Função para copiar elementos
void copiarArray(int origem[], int destino[], int indiceOrigem, int indiceDestino, int tamanho) {
    if (indiceDestino >= tamanho) {
        return;
    }
    
    destino[indiceDestino] = origem[indiceOrigem];
    copiarArray(origem, destino, indiceOrigem + 1, indiceDestino + 1, tamanho);
}

// Função para juntar dois arrays organizados
void juntarArrays(int arr[], int L[], int R[], int n1, int n2, int k, int i, int j) {
    if (i >= n1) {
        copiarRestante(arr, R, k, j, n2);
        return;
    }
    
    if (j >= n2) {
        copiarRestante(arr, L, k, i, n1);
        return;
    }
    
    if (L[i] <= R[j]) {
        arr[k] = L[i];
        juntarArrays(arr, L, R, n1, n2, k + 1, i + 1, j);
    } else {
        arr[k] = R[j];
        juntarArrays(arr, L, R, n1, n2, k + 1, i, j + 1);
    }
}

// Função para copiar os elementos restantes
void copiarRestante(int destino[], int origem[], int k, int i, int tamanho) {
    if (i >= tamanho) {
        return;
    }
    
    destino[k] = origem[i];
    copiarRestante(destino, origem, k + 1, i + 1, tamanho);
}

// Função principal do Merge Sort
void mergeSort(int arr[], int esq, int dir) {
    if (esq >= dir) {
        return;
    }
    
    int meio = esq + (dir - esq) / 2;
    mergeSort(arr, esq, meio);
    mergeSort(arr, meio + 1, dir);
    merge(arr, esq, meio, dir);
}

// Função para exibir os prontuários
void exibirProntuarios(int arr[], int indice, int tamanho, int contador) {
    if (indice >= tamanho) {
        printf("\n");
        return;
    }
    
    printf("%d ", arr[indice]);
    
    if ((contador + 1) % 10 == 0) {
        printf("\n");
    }
    
    exibirProntuarios(arr, indice + 1, tamanho, contador + 1);
}

int main() {
    int n, modo;
    
    printf("=== SISTEMA DE ORGANIZAÇÃO DE PRONTUÁRIOS ===\n\n");
    
    printf("Escolha o modo:\n");
    printf("1 - Modo TESTE (você escolhe quantos prontuários)\n");
    printf("2 - Modo AUTOMÁTICO (3500 prontuários gerados automaticamente)\n");
    printf("Opção: ");
    scanf("%d", &modo);
    
    if (modo == 1) {
        printf("\nQuantos prontuários deseja testar? ");
        scanf("%d", &n);
        
        if (n <= 0 || n > 10000) {
            printf("Número inválido! Use entre 1 e 10000.\n");
            return 1;
        }
    } else {
        n = 3500;
        printf("\nModo automático: 3500 prontuários\n");
    }
    
    int *prontuarios = (int*)malloc(n * sizeof(int));
    
    if (prontuarios == NULL) {
        printf("Erro ao alocar memória!\n");
        return 1;
    }
    
    if (modo == 1) {
        printf("\nDigite os números de identificação dos pacientes:\n");
        printf("(Números devem ser maiores que 0 e não podem repetir)\n\n");
        lerProntuarios(prontuarios, n, 0);
    } else {
        printf("\nGerando números aleatórios únicos...\n");
        srand(time(NULL));
        gerarNumerosAleatorios(prontuarios, n, 0, 1, 100000);
        printf("Números gerados!\n");
    }
    
    printf("\n--- PRONTUÁRIOS ANTES DA ORGANIZAÇÃO ---");
    if (n <= 100) {
        exibirProntuarios(prontuarios, 0, n, 0);
    } else {
        printf("\n(Mostrando apenas os primeiros 50 e últimos 50)\n");
        printf("\nPrimeiros 50:\n");
        exibirProntuarios(prontuarios, 0, 50, 0);
        printf("\nÚltimos 50:\n");
        exibirProntuarios(prontuarios, n - 50, n, 0);
    }
    
    printf("\nOrganizando prontuários com Merge Sort...\n");
    
    mergeSort(prontuarios, 0, n - 1);
    
    printf("Organização concluída!\n");
    
    printf("\n--- PRONTUÁRIOS DEPOIS DA ORGANIZAÇÃO ---");
    if (n <= 100) {
        exibirProntuarios(prontuarios, 0, n, 0);
    } else {
        printf("\n(Mostrando apenas os primeiros 50 e últimos 50)\n");
        printf("\nPrimeiros 50:\n");
        exibirProntuarios(prontuarios, 0, 50, 0);
        printf("\nÚltimos 50:\n");
        exibirProntuarios(prontuarios, n - 50, n, 0);
    }
    
    free(prontuarios);
    
    return 0;
}
