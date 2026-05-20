#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ficheiros.h"

// funcao auxiliar que conta as barras para saber se a linha é aluno ou despesa
int contarBarras(char linha[]) {

    int i;
    int barras = 0;

    for(i = 0; linha[i] != '\0'; i++) {

        if(linha[i] == '|')
            barras++;
    }

    return barras;
}

// carrega os dados do ficheiro para a memoria ram ao iniciar o programa
void carregarDados(Aluno **lista) {

    FILE *f;

    char linha[500]; // 

    f = fopen("Dados.txt", "r"); // abre o ficheiro em modo de leitura

    if(f == NULL) {

        printf("\nFicheiro nao encontrado.\n");
        return;
    }

    Aluno *ultimoAluno = NULL; // guarda o ultimo aluno lido para associar as despesas

    // ciclo que le o ficheiro linha a linha ate ao fim
    while(fgets(linha, sizeof(linha), f)) {

        linha[strcspn(linha, "\n")] = '\0'; // remove o enter do fim da linha

        int barras = contarBarras(linha);

        if(barras == 5) { // se tem 5 barras e uma linha de aluno

            Aluno *novo = malloc(sizeof(Aluno)); // aloca memoria para o aluno

            // extrai os dados do aluno separados por barras
            sscanf(linha,
                   "%[^|]|%[^|]|%[^|]|%d|%d|%f",
                   novo->nome,
                   novo->dataNascimento,
                   novo->curso,
                   &novo->ano,
                   &novo->numero,
                   &novo->saldo);

            novo->despesas = NULL; // comeca sem despesas

            // insere o aluno no inicio da lista ligada
            novo->seguinte = *lista;
            *lista = novo;

            ultimoAluno = novo; // atualiza o ponteiro do ultimo aluno lido
        }

        else if(barras == 2 && ultimoAluno != NULL) { // se tem 2 barras e uma despesa

            Despesa *nova = malloc(sizeof(Despesa)); // aloca memoria para a despesa

            // extrai os dados da despesa separados por barras
            sscanf(linha,
                   "%f|%[^|]|%[^\n]",
                   &nova->valor,
                   nova->descricao,
                   nova->data);

            // insere a despesa no inicio da lista de despesas do ultimo aluno
            nova->seguinte = ultimoAluno->despesas;
            ultimoAluno->despesas = nova;
        }
    }

    fclose(f); // fecha o ficheiro apos ler tudo
}

// grava todos os dados da memoria ram de volta no ficheiro de texto ao sair
void guardarDados(Aluno *lista) {

    FILE *f;

    f = fopen("Dados.txt", "w"); // abre em modo de escrita para substituir o antigo

    if(f == NULL) {

        printf("\nErro ao guardar ficheiro.\n");
        return;
    }

    // percorre a lista de alunos para gravar no ficheiro
    while(lista != NULL) {

        // escreve a linha do aluno formatada com barras
        fprintf(f,
                "%s|%s|%s|%d|%d|%.2f\n",
                lista->nome,
                lista->dataNascimento,
                lista->curso,
                lista->ano,
                lista->numero,
                lista->saldo);

        Despesa *d = lista->despesas;

        // percorre e grava as despesas deste aluno logo abaixo dele
        while(d != NULL) {

            fprintf(f,
                    "%.2f|%s|%s\n",
                    d->valor,
                    d->descricao,
                    d->data);

            d = d->seguinte; // avanca para a proxima despesa
        }

        lista = lista->seguinte; // avanca para o proximo aluno
    }

    fclose(f); // fecha e guarda o ficheiro no disco
}