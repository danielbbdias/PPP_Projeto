#include <stdio.h>

#include "alunos.h"
#include "ficheiros.h"

int main() {

    Aluno *listaAlunos = NULL;

    int opcao;

    carregarDados(&listaAlunos);

    do {

        printf("\n===== BAR DOS ALUNOS =====\n");

        printf("1 - Inserir aluno\n");
        printf("2 - Eliminar aluno\n");
        printf("3 - Listar alunos\n");
        printf("4 - Carregar saldo\n");
        printf("5 - Efetuar despesa\n");
        printf("0 - Sair\n");

        printf("\nOpcao: ");
        scanf("%d", &opcao);

        if(opcao == 1) {

            inserirAluno(&listaAlunos);
        }

        else if(opcao == 2) {

            eliminarAluno(&listaAlunos);
        }

        else if(opcao == 3) {

            listarAlunos(listaAlunos);
        }

        else if(opcao == 4) {

            carregarSaldo(listaAlunos);
        }

        else if(opcao == 5) {

            efetuarDespesa(listaAlunos);
        }

        else if(opcao == 0) {

            guardarDados(listaAlunos);

            libertarMemoria(listaAlunos);

            printf("\nDados guardados.\n");
        }

        else {

            printf("\nOpcao invalida.\n");
        }

    } while(opcao != 0);

    return 0;
}
