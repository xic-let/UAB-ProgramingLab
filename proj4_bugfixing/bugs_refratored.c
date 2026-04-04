#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

// Estrutura para armazenar dados de um estudante
typedef struct {
    char nome[50];
    float nota;
} Estudante;


// Protótipos das funções
void adicionarEstudante(Estudante **estudantes, int *numEstudantes, char* nome, float nota);
float calcularMedia(Estudante *estudantes, int numEstudantes);
void listarEstudantes(Estudante *estudantes, int numEstudantes);
void libertarMemoria(Estudante *estudantes);

// Função principal
int main(void) {
    char nome[50];
    float nota;
    setlocale(LC_ALL, "PT");
    int numEstudantes = 0;
    Estudante* estudantes = (Estudante*)malloc(10 * sizeof(Estudante));
    int opcao;
    
    do {
        printf("\n=== MENU ===\n");
        printf("1. Adicionar estudante\n");
        printf("2. Calcular média\n");
        printf("3. Listar estudantes\n");
        printf("0. Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                printf("Nome: ");
                scanf("%s", nome);
                printf("Nota: ");
                scanf("%f", &nota);
                adicionarEstudante(&estudantes, &numEstudantes, nome, nota);
                break;
            case 2:
                printf("Média: %.2f\n", calcularMedia(estudantes, numEstudantes));
                break;
            case 3:
                listarEstudantes(estudantes, numEstudantes);
                break;
        }
    } while(opcao != 0);
    
    libertarMemoria(estudantes);
    return 0;
}

// Adiciona um estudante à lista
void adicionarEstudante(Estudante **estudantes, int *numEstudantes, char* nome, float nota) {
    if (nota < 0.0 || nota > 20.0) {
            printf("Nota inválida! A nota deve estar entre 0.0 e 20.0.\n");
            return;
        }
    if(*numEstudantes < 10) {
        strcpy((*estudantes)[*numEstudantes].nome, nome);
        (*estudantes)[*numEstudantes].nota = nota;
        (*numEstudantes)++;
        printf("Estudante adicionado com sucesso!\n");
    } else {
        printf("Lista cheia!\n");
    }
}

// Calcula a média das notas
float calcularMedia(Estudante *estudantes, int numEstudantes) {
    float soma = 0.0;
    int i;
    
    if(numEstudantes > 0) {
        for(i = 0; i < numEstudantes; i++) {
            soma = soma + estudantes[i].nota;
        }
    } else {
        printf("Nenhum estudante registado para calcular a média.\n");
        return 0.0;
    }
    return soma / numEstudantes;
}

// Lista todos os estudantes
void listarEstudantes(Estudante *estudantes, int numEstudantes) {
    int i;
    
    if(numEstudantes == 0) {
        printf("Nenhum estudante registado.\n");
        return;
    }
    
    printf("\n=== Lista de Estudantes ===\n");
    for(i = 0; i < numEstudantes; i++) {
        printf("%d. %s - %.2f\n", i+1, estudantes[i].nome, estudantes[i].nota);
    }
}

// Liberta a memória alocada
void libertarMemoria(Estudante *estudantes) {
    printf("A libertar memória...\n");
    free(estudantes);
}