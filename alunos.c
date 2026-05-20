#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alunos.h"

// funcao auxiliar que procura um aluno pelo numero (devolve o endereco ou null)
Aluno *procurarAluno(Aluno *lista, int numero) {

    while(lista != NULL) {

        if(lista->numero == numero)
            return lista;

        lista = lista->seguinte;
    }

    return NULL;
}

// funcao para registar um novo aluno por ordem alfabetica
void inserirAluno(Aluno **lista) {

    Aluno *novo;

    novo = malloc(sizeof(Aluno)); // aloca memoria ram para o novo aluno

    if(novo == NULL) {

        printf("\nErro de memoria.\n");
        return;
    }

    // consome o enter que sobra do menu para nao saltar a leitura do nome
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    // leitura dos dados com limites seguros para evitar erros de memoria
    printf("\nNome: ");
    scanf(" %99[^\n]", novo->nome);

    printf("Data nascimento: ");
    scanf(" %19[^\n]", novo->dataNascimento);

    printf("Curso: ");
    scanf(" %99[^\n]", novo->curso);

    printf("Ano: ");
    scanf("%d", &novo->ano);

    printf("Numero: ");
    scanf("%d", &novo->numero);

    // validacao para nao deixar repetir o numero de aluno
    if(procurarAluno(*lista, novo->numero) != NULL) {

        printf("\nNumero já existente.\n");
        free(novo);
        return;
    }

    printf("Saldo inicial: ");
    scanf("%f", &novo->saldo);

    novo->despesas = NULL;

    // listagem por ordem alfabetica
    Aluno *atual = *lista;
    Aluno *anterior = NULL;

    // percorre a lista para achar a posicao certa comparando os nomes
    while (atual != NULL && strcmp(novo->nome, atual->nome) > 0) {
        anterior = atual;
        atual = atual->seguinte;
    }

    // caso 1: insere no inicio da lista (se for o primeiro ou lista vazia)
    if (anterior == NULL) {
        novo->seguinte = *lista;
        *lista = novo;
    } 
    // caso 2: insere no meio ou no fim da lista
    else {
        novo->seguinte = atual;
        anterior->seguinte = novo;
    }

    printf("\nAluno inserido por ordem alfabetica.\n");
}

// funcao para listar todos os alunos no ecra
void listarAlunos(Aluno *lista) {

    if(lista == NULL) {

        printf("\nSem alunos.\n");
        return;
    }

    // percorre a lista ja ordenada e mostra os dados
    while(lista != NULL) {

        printf("\n-------------------------\n");
        printf("Nome: %s\n", lista->nome);
        printf("Numero: %d\n", lista->numero);
        printf("Curso: %s (Ano: %d)\n", lista->curso, lista->ano);
        printf("Saldo: %.2f\n", lista->saldo);

        lista = lista->seguinte;
    }
}

// funcao para remover um aluno e as suas despesas
void eliminarAluno(Aluno **lista) {

    int numero;

    printf("\nNumero do aluno a eliminar: ");
    scanf("%d", &numero);

    Aluno *atual = *lista;
    Aluno *anterior = NULL;

    // procura o aluno na lista para o desligar
    while(atual != NULL && atual->numero != numero) {

        anterior = atual;
        atual = atual->seguinte;
    }

    if(atual == NULL) {

        printf("\nAluno nao encontrado.\n");
        return;
    }

    // limpa primeiro a sub-lista de despesas do aluno
    Despesa *dAtual = atual->despesas;

    while(dAtual != NULL) {

        Despesa *dAux = dAtual;
        dAtual = dAtual->seguinte;
        free(dAux);
    }

    // desliga o no do aluno da lista principal
    if(anterior == NULL) {

        *lista = atual->seguinte;
    }
    else {

        anterior->seguinte = atual->seguinte;
    }

    free(atual); // liberta o aluno da memoria ram

    printf("\nAluno eliminado com sucesso.\n");
}

// funcao para carregar dinheiro na conta do aluno
void carregarSaldo(Aluno *lista) {

    int numero;
    float valor;

    printf("\nNumero do aluno: ");
    scanf("%d", &numero);

    Aluno *a = procurarAluno(lista, numero);

    if(a == NULL) {

        printf("\nAluno nao encontrado.\n");
        return;
    }

    printf("Valor a carregar: ");
    scanf("%f", &valor);

    if(valor <= 0) {

        printf("\nValor invalido.\n");
        return;
    }

    a->saldo += valor;

    printf("\nSaldo updated.\n");
}

// funcao para registar uma despesa controlando o saldo
void efetuarDespesa(Aluno *lista) {

    int numero;

    printf("\nNumero do aluno: ");
    scanf("%d", &numero);

    Aluno *a = procurarAluno(lista, numero);

    if(a == NULL) {

        printf("\nAluno nao encontrado.\n");
        return;
    }

    Despesa *nova = malloc(sizeof(Despesa)); // aloca memoria para a despesa

    if(nova == NULL) {

        printf("\nErro de memoria.\n");
        return;
    }

    printf("Valor: ");
    scanf("%f", &nova->valor);

    // nao deixa o saldo ficar negativo
    if(nova->valor > a->saldo) {

        printf("\nSaldo insuficiente.\n");
        free(nova);
        return;
    }

    printf("Descricao: ");
    scanf(" %99[^\n]", nova->descricao);

    printf("Data: ");
    scanf(" %19[^\n]", nova->data);

    a->saldo -= nova->valor;

    // mete a despesa na lista do aluno
    nova->seguinte = a->despesas;
    a->despesas = nova;

    printf("\nDespesa registada.\n");
}

// limpa toda a memoria ao fechar o programa para evitar leaks
void libertarMemoria(Aluno *lista) {

    while(lista != NULL) {

        Aluno *auxAluno = lista;

        Despesa *d = lista->despesas;

        while(d != NULL) {

            Despesa *auxDesp = d;
            d = d->seguinte;
            free(auxDesp);
        }

        lista = lista->seguinte;
        free(auxAluno);
    }
}