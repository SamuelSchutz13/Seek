
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TAREFAS 500
#define TAM 100

typedef struct {
    int codigo;
    char titulo[TAM];
    char descricao[200];
    char categoria[50];
    char prazo[20];
    int prioridade;
    int status;
} Tarefa;

Tarefa tarefas[MAX_TAREFAS];

int totalTarefas = 0;
int proximoCodigo = 1;
int totalBuscas = 0;

void linha() {
    printf("+--------------------------------------------------+\n");
}

void cabecalho(char titulo[]) {
    printf("\n");
    linha();
    printf("|                    O P E N S E E K               |\n");
    printf("|             SISTEMA DE BUSCA INTELIGENTE         |\n");
    linha();
    printf("| %-48.48s |\n", titulo);
    linha();
}

void sucesso(char texto[]) {
    printf("\n[OK] %s\n", texto);
}

void erro(char texto[]) {
    printf("\n[ERRO] %s\n", texto);
}

void aviso(char texto[]) {
    printf("\n[!] %s\n", texto);
}

void pausar() {
    char buffer[10];
    printf("\nPressione ENTER para continuar...");
    fgets(buffer, sizeof(buffer), stdin);
}

void lerTexto(char destino[], int tamanho, char mensagem[]) {
    printf("%s", mensagem);

    if(fgets(destino, tamanho, stdin)) {
        size_t n = strlen(destino);

        if(n > 0 && destino[n - 1] == '\n') {
            destino[n - 1] = '\0';
        } else {
            int c;
            while((c = getchar()) != '\n' && c != EOF);
        }
    }
}

int lerNumero(char mensagem[]) {
    char entrada[50];
    char *fim;

    printf("%s", mensagem);

    if(!fgets(entrada, sizeof(entrada), stdin)) {
        return -1;
    }

    long valor = strtol(entrada, &fim, 10);

    while(*fim == ' ' || *fim == '\t') {
        fim++;
    }

    if(fim == entrada || (*fim != '\n' && *fim != '\0')) {
        return -1;
    }

    if(valor < 0 || valor > 2147483647L) {
        return -1;
    }

    return (int)valor;
}

int contemTexto(char texto[], char busca[]) {
    char textoTemp[250];
    char buscaTemp[250];

    size_t a = strlen(texto);
    size_t b = strlen(busca);

    if(a >= sizeof(textoTemp) || b >= sizeof(buscaTemp)) {
        return 0;
    }

    for(size_t i = 0; i <= a; i++) {
        textoTemp[i] = (char)tolower((unsigned char)texto[i]);
    }

    for(size_t i = 0; i <= b; i++) {
        buscaTemp[i] = (char)tolower((unsigned char)busca[i]);
    }

    return strstr(textoTemp, buscaTemp) != NULL;
}

void exibirTarefa(Tarefa t) {
    printf("\n+--------------------------------------------------+\n");
    printf(" Codigo: #%03d\n", t.codigo);
    printf(" Titulo: %s\n", t.titulo);
    printf(" Categoria: %s\n", t.categoria);
    printf(" Descricao: %s\n", t.descricao);
    printf(" Prazo: %s\n", t.prazo);

    printf(" Prioridade: %s\n",
           t.prioridade == 3 ? "ALTA" :
           t.prioridade == 2 ? "MEDIA" : "BAIXA");

    printf(" Status: %s\n",
           t.status == 0 ? "PENDENTE" :
           t.status == 1 ? "EM ANDAMENTO" :
           "CONCLUIDA");

    printf("+--------------------------------------------------+\n");
}

void cadastrarTarefa() {
    cabecalho("CADASTRAR NOVA TAREFA");

    if(totalTarefas >= MAX_TAREFAS) {
        erro("Limite de tarefas atingido!");
        pausar();
        return;
    }

    Tarefa t;

    t.codigo = proximoCodigo++;

    lerTexto(t.titulo, TAM, "\nTitulo: ");

    if(strlen(t.titulo) == 0) {
        erro("Titulo invalido!");
        proximoCodigo--;
        pausar();
        return;
    }

    lerTexto(t.descricao, 200, "Descricao: ");
    lerTexto(t.categoria, 50, "Categoria: ");

    if(strlen(t.categoria) == 0) {
        erro("Categoria obrigatoria!");
        proximoCodigo--;
        pausar();
        return;
    }

    lerTexto(t.prazo, 20, "Prazo (DD/MM/AAAA): ");

    printf("\nPRIORIDADE\n");
    printf("[1] Baixa\n");
    printf("[2] Media\n");
    printf("[3] Alta\n");

    t.prioridade = lerNumero("\nEscolha: ");

    if(t.prioridade < 1 || t.prioridade > 3) {
        erro("Prioridade invalida!");
        proximoCodigo--;
        pausar();
        return;
    }

    t.status = 0;

    tarefas[totalTarefas++] = t;

    sucesso("Tarefa cadastrada!");
    printf("Codigo gerado: #%03d\n", t.codigo);

    pausar();
}

void buscarPorNome() {
    cabecalho("BUSCA POR PALAVRA-CHAVE");

    char busca[TAM];

    lerTexto(busca, TAM, "\nDigite o termo de busca: ");

    if(strlen(busca) == 0) {
        erro("Digite um termo valido!");
        pausar();
        return;
    }

    totalBuscas++;

    int encontrados = 0;

    printf("\nRESULTADOS DA BUSCA\n");

    for(int i = 0; i < totalTarefas; i++) {
        if(contemTexto(tarefas[i].titulo, busca) ||
           contemTexto(tarefas[i].descricao, busca) ||
           contemTexto(tarefas[i].categoria, busca)) {

            exibirTarefa(tarefas[i]);
            encontrados++;
        }
    }

    printf("\nResultados encontrados: %d\n", encontrados);

    if(encontrados == 0) {
        aviso("Nenhuma tarefa corresponde a pesquisa.");
    }

    pausar();
}

void buscarPorCodigo() {
    cabecalho("BUSCA POR CODIGO");

    int codigo = lerNumero("\nCodigo da tarefa: ");

    if(codigo < 0) {
        erro("Codigo invalido!");
        pausar();
        return;
    }

    totalBuscas++;

    for(int i = 0; i < totalTarefas; i++) {
        if(tarefas[i].codigo == codigo) {
            exibirTarefa(tarefas[i]);
            pausar();
            return;
        }
    }

    erro("Tarefa nao encontrada!");
    pausar();
}

void buscarPorCategoria() {
    cabecalho("BUSCA POR CATEGORIA");

    char categoria[50];

    lerTexto(categoria, 50, "\nCategoria desejada: ");

    if(strlen(categoria) == 0) {
        erro("Categoria invalida!");
        pausar();
        return;
    }

    totalBuscas++;

    int encontrados = 0;

    for(int i = 0; i < totalTarefas; i++) {
        if(contemTexto(tarefas[i].categoria, categoria)) {
            exibirTarefa(tarefas[i]);
            encontrados++;
        }
    }

    printf("\nResultados: %d\n", encontrados);

    if(encontrados == 0) {
        aviso("Nenhuma tarefa encontrada.");
    }

    pausar();
}

void buscaAvancada() {
    cabecalho("BUSCA AVANCADA");

    printf("\nDigite 0 para ignorar um filtro.\n");

    printf("\nPRIORIDADE\n");
    printf("[0] Todas\n");
    printf("[1] Baixa\n");
    printf("[2] Media\n");
    printf("[3] Alta\n");

    int prioridade = lerNumero("\nPrioridade: ");

    if(prioridade < 0 || prioridade > 3) {
        erro("Prioridade invalida!");
        pausar();
        return;
    }

    printf("\nSTATUS\n");
    printf("[0] Todos\n");
    printf("[1] Pendente\n");
    printf("[2] Em andamento\n");
    printf("[3] Concluida\n");

    int status = lerNumero("\nStatus: ");

    if(status < 0 || status > 3) {
        erro("Status invalido!");
        pausar();
        return;
    }

    char categoria[50];

    lerTexto(categoria, 50,
             "\nCategoria (ENTER para ignorar): ");

    totalBuscas++;

    int encontrados = 0;

    printf("\nRESULTADOS FILTRADOS\n");

    for(int i = 0; i < totalTarefas; i++) {
        int prioridadeOK = prioridade == 0 ||
                           tarefas[i].prioridade == prioridade;

        int statusOK = status == 0 ||
                       tarefas[i].status == status - 1;

        int categoriaOK = strlen(categoria) == 0 ||
                          contemTexto(tarefas[i].categoria, categoria);

        if(prioridadeOK && statusOK && categoriaOK) {
            exibirTarefa(tarefas[i]);
            encontrados++;
        }
    }

    printf("\nTotal encontrado: %d\n", encontrados);

    if(encontrados == 0) {
        aviso("Nenhuma tarefa corresponde aos filtros.");
    }

    pausar();
}

void listarTarefas() {
    cabecalho("TODAS AS TAREFAS");

    if(totalTarefas == 0) {
        aviso("Nenhuma tarefa cadastrada.");
        pausar();
        return;
    }

    for(int i = 0; i < totalTarefas; i++) {
        exibirTarefa(tarefas[i]);
    }

    printf("\nTotal de tarefas: %d\n", totalTarefas);

    pausar();
}

void atualizarStatus() {
    cabecalho("ATUALIZAR STATUS");

    int codigo = lerNumero("\nCodigo da tarefa: ");

    if(codigo < 0) {
        erro("Codigo invalido!");
        pausar();
        return;
    }

    for(int i = 0; i < totalTarefas; i++) {
        if(tarefas[i].codigo == codigo) {
            printf("\nTarefa: %s\n", tarefas[i].titulo);

            printf("\n[1] Pendente\n");
            printf("[2] Em andamento\n");
            printf("[3] Concluida\n");

            int status = lerNumero("\nNovo status: ");

            if(status < 1 || status > 3) {
                erro("Status invalido!");
                pausar();
                return;
            }

            tarefas[i].status = status - 1;

            sucesso("Status atualizado!");
            pausar();
            return;
        }
    }

    erro("Tarefa nao encontrada!");
    pausar();
}

void excluirTarefa() {
    cabecalho("EXCLUIR TAREFA");

    int codigo = lerNumero("\nCodigo da tarefa: ");

    if(codigo < 0) {
        erro("Codigo invalido!");
        pausar();
        return;
    }

    for(int i = 0; i < totalTarefas; i++) {
        if(tarefas[i].codigo == codigo) {
            int confirmar = lerNumero(
                "Confirmar exclusao? (1=Sim / 2=Nao): "
            );

            if(confirmar != 1) {
                aviso("Operacao cancelada.");
                pausar();
                return;
            }

            for(int j = i; j < totalTarefas - 1; j++) {
                tarefas[j] = tarefas[j + 1];
            }

            totalTarefas--;

            sucesso("Tarefa removida!");
            pausar();
            return;
        }
    }

    erro("Tarefa nao encontrada!");
    pausar();
}

void estatisticas() {
    cabecalho("ESTATISTICAS DO SISTEMA");

    int pendentes = 0;
    int andamento = 0;
    int concluidas = 0;
    int alta = 0;

    for(int i = 0; i < totalTarefas; i++) {
        if(tarefas[i].status == 0) pendentes++;
        if(tarefas[i].status == 1) andamento++;
        if(tarefas[i].status == 2) concluidas++;

        if(tarefas[i].prioridade == 3) alta++;
    }

    printf("\nTAREFAS CADASTRADAS: %d\n", totalTarefas);

    linha();

    printf("Pendentes: %d\n", pendentes);
    printf("Em andamento: %d\n", andamento);
    printf("Concluidas: %d\n", concluidas);
    printf("Alta prioridade: %d\n", alta);

    linha();

    printf("Pesquisas realizadas: %d\n", totalBuscas);

    if(totalTarefas > 0) {
        printf("Conclusao: %d%%\n",
               concluidas * 100 / totalTarefas);
    } else {
        printf("Conclusao: 0%%\n");
    }

    pausar();
}

void menuBusca() {
    int opcao;

    do {
        cabecalho("CENTRAL DE BUSCAS");

        printf("\n[1] Buscar por palavra-chave\n");
        printf("[2] Buscar por codigo\n");
        printf("[3] Buscar por categoria\n");
        printf("[4] Busca avancada\n");
        printf("\n[0] Voltar\n");

        opcao = lerNumero("\nEscolha: ");

        switch(opcao) {
            case 1: buscarPorNome(); break;
            case 2: buscarPorCodigo(); break;
            case 3: buscarPorCategoria(); break;
            case 4: buscaAvancada(); break;
            case 0: break;

            default:
                erro("Opcao invalida!");
                pausar();
        }

    } while(opcao != 0);
}

void menuPrincipal() {
    int opcao;

    do {
        cabecalho("PAINEL PRINCIPAL");

        printf("\n");
        printf("  TAREFAS CADASTRADAS: %d\n", totalTarefas);
        printf("  BUSCAS REALIZADAS:   %d\n", totalBuscas);

        linha();

        printf("\n  PESQUISA\n\n");
        printf("  [1] Central de buscas\n");
        printf("  [2] Listar todas as tarefas\n");

        printf("\n  GERENCIAMENTO\n\n");
        printf("  [3] Cadastrar tarefa\n");
        printf("  [4] Atualizar status\n");
        printf("  [5] Excluir tarefa\n");

        printf("\n  ANALISE\n\n");
        printf("  [6] Estatisticas\n");

        printf("\n  [0] Encerrar sistema\n");

        linha();

        opcao = lerNumero("\nDigite uma opcao: ");

        switch(opcao) {
            case 1: menuBusca(); break;
            case 2: listarTarefas(); break;
            case 3: cadastrarTarefa(); break;
            case 4: atualizarStatus(); break;
            case 5: excluirTarefa(); break;
            case 6: estatisticas(); break;

            case 0:
                cabecalho("ENCERRAMENTO");
                sucesso("Obrigado por utilizar o OpenSeek!");
                printf("\nSearch. Find. Organize.\n");
                break;

            default:
                erro("Opcao inexistente!");
                pausar();
        }

    } while(opcao != 0);
}

int main() {
    menuPrincipal();
    return 0;
}
