#ifndef ALUNOS_H
#define ALUNOS_H

// estrutura que guarda cada despesa individual
typedef struct despesa {
    float valor;
    char descricao[100];
    char data[20];
    struct despesa *seguinte; // apontador para a próxima despesa do mesmo aluno
} Despesa;

// estrutura que guarda os dados do Aluno 
typedef struct aluno {
    char nome[100];
    char dataNascimento[20];
    char curso[100];
    int ano;
    int numero;
    float saldo;
    
    Despesa *despesas;       // apontador para o início da lista de despesas deste aluno
    struct aluno *seguinte;  // apontador para o próximo aluno da lista
} Aluno;

//funções do sistema
void inserirAluno(Aluno **lista);
void eliminarAluno(Aluno **lista);
void listarAlunos(Aluno *lista);
Aluno *procurarAluno(Aluno *lista, int numero);
void carregarSaldo(Aluno *lista);
void efetuarDespesa(Aluno *lista);
void libertarMemoria(Aluno *lista);

#endif