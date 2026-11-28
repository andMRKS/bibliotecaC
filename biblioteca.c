/* ============================================================================
 * INSTITUICAO: UniCesumar
 * CURSO: Analise e Desenvolvimento de Sistemas
 * DISCIPLINA: Linguagem e Tecnicas de Programacao
 * ATIVIDADE: MAPA - Sistema de Gerenciamento de Biblioteca em Linguagem C
 * COMPATIBILIDADE: Padrao ANSI C (C89/C90) e Dev-C++
 * ============================================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ============================================================================
 * CONSTANTES DO SISTEMA
 * ============================================================================ */
#define MAX_LIVROS 100
#define MAX_USUARIOS 100
#define MAX_EMPRESTIMOS 500
#define PRAZO_EMPRESTIMO_DIAS 7

#define ARQ_LIVROS "livros.txt"
#define ARQ_USUARIOS "usuarios.txt"
#define ARQ_EMPRESTIMOS "emprestimos.txt"

#define BKP_LIVROS "livros_backup.txt"
#define BKP_USUARIOS "usuarios_backup.txt"
#define BKP_EMPRESTIMOS "emprestimos_backup.txt"

/* ============================================================================
 * DECLARACAO DAS ESTRUTURAS (STRUCTS)
 * ============================================================================ */

/* Estrutura auxiliar para representar datas (dia, mes e ano) */
typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

/* Estrutura principal para representar um Livro */
typedef struct {
    int codigo;
    char titulo[101];
    char autor[81];
    char editora[61];
    int anoPublicacao;
    int exemplaresDisponiveis;
    char status[20]; /* "Disponivel" ou "Emprestado" */
} Livro;

/* Estrutura principal para representar um Usuario */
typedef struct {
    int matricula;
    char nome[101];
    char curso[51];
    char telefone[16];
    Data dataCadastro;
} Usuario;

/* Estrutura principal para representar um Emprestimo */
typedef struct {
    int codigo;
    int matriculaUsuario;
    int codigoLivro;
    Data dataEmprestimo;
    Data dataPrevistaDevolucao;
    char status[15]; /* "Ativo" ou "Devolvido" */
} Emprestimo;

/* ============================================================================
 * PROTOTIPOS DAS FUNCOES
 * ============================================================================ */

/* Funcoes utilitarias de entrada, texto e datas */
void limparBuffer(void);
void lerString(char *destino, int tamanhoMax);
void removerQuebraLinha(char *str);
void converterMinusculo(const char *origem, char *destino);
int contemTextoIgnorandoCaso(const char *texto, const char *busca);
void pausarTela(void);
void limparTela(void);

int ehAnoBissexto(int ano);
int diasNoMes(int mes, int ano);
int validarData(Data d);
Data lerDataValida(const char *mensagem);
Data adicionarDiasData(Data d, int dias);
long dataParaDiasAbsolutos(Data d);
int calcularDiasAtraso(Data dataPrevista, Data dataAtual);

/* Funcoes de inicializacao e persistencia em arquivos */
void inicializarEstruturas(Livro livros[], int *qtdLivros,
                           Usuario usuarios[], int *qtdUsuarios,
                           Emprestimo emprestimos[], int *qtdEmprestimos);
void atualizarStatusLivro(Livro *livro);
void criarBackupArquivo(const char *origem, const char *destino);
void salvarLivros(const Livro livros[], int qtdLivros);
void salvarUsuarios(const Usuario usuarios[], int qtdUsuarios);
void salvarEmprestimos(const Emprestimo emprestimos[], int qtdEmprestimos);
void salvarTodosDados(const Livro livros[], int qtdLivros,
                      const Usuario usuarios[], int qtdUsuarios,
                      const Emprestimo emprestimos[], int qtdEmprestimos);
void carregarLivros(Livro livros[], int *qtdLivros);
void carregarUsuarios(Usuario usuarios[], int *qtdUsuarios);
void carregarEmprestimos(Emprestimo emprestimos[], int *qtdEmprestimos);
void carregarTodosDados(Livro livros[], int *qtdLivros,
                        Usuario usuarios[], int *qtdUsuarios,
                        Emprestimo emprestimos[], int *qtdEmprestimos);

/* Funcoes auxiliares de busca por indice */
int buscarIndiceLivroPorCodigo(const Livro livros[], int qtdLivros, int codigo);
int buscarIndiceUsuarioPorMatricula(const Usuario usuarios[], int qtdUsuarios, int matricula);
int buscarIndiceEmprestimoPorCodigo(const Emprestimo emprestimos[], int qtdEmprestimos, int codigo);

/* Funcoes de gerenciamento de livros */
void cadastrarLivro(Livro livros[], int *qtdLivros);
void exibirLivro(Livro l);
void listarLivros(const Livro livros[], int qtdLivros);
void pesquisarLivroPorCodigo(const Livro livros[], int qtdLivros);
void pesquisarLivroPorTitulo(const Livro livros[], int qtdLivros);
void pesquisarLivroPorAutor(const Livro livros[], int qtdLivros);
void buscaAvancadaLivros(const Livro livros[], int qtdLivros);

/* Funcoes de gerenciamento de usuarios */
void cadastrarUsuario(Usuario usuarios[], int *qtdUsuarios);
void exibirUsuario(Usuario u);
void listarUsuarios(const Usuario usuarios[], int qtdUsuarios);
void pesquisarUsuarioPorMatricula(const Usuario usuarios[], int qtdUsuarios);
void pesquisarUsuarioPorNome(const Usuario usuarios[], int qtdUsuarios);

/* Funcoes de gerenciamento de emprestimos */
int gerarProximoCodigoEmprestimo(const Emprestimo emprestimos[], int qtdEmprestimos);
void realizarEmprestimo(Livro livros[], int qtdLivros,
                        const Usuario usuarios[], int qtdUsuarios,
                        Emprestimo emprestimos[], int *qtdEmprestimos);
void realizarDevolucao(Livro livros[], int qtdLivros,
                       Emprestimo emprestimos[], int qtdEmprestimos);
void listarEmprestimosAtivos(const Emprestimo emprestimos[], int qtdEmprestimos,
                             const Livro livros[], int qtdLivros,
                             const Usuario usuarios[], int qtdUsuarios);
void renovarEmprestimo(Emprestimo emprestimos[], int qtdEmprestimos);
void listarEmprestimosAtrasados(const Emprestimo emprestimos[], int qtdEmprestimos,
                                const Livro livros[], int qtdLivros,
                                const Usuario usuarios[], int qtdUsuarios);

/* Funcoes de relatorios */
void relatorioLivrosMaisEmprestados(const Livro livros[], int qtdLivros,
                                   const Emprestimo emprestimos[], int qtdEmprestimos);
void relatorioUsuariosComAtraso(const Emprestimo emprestimos[], int qtdEmprestimos,
                                const Livro livros[], int qtdLivros,
                                const Usuario usuarios[], int qtdUsuarios);
void relatorioGeralEmprestimos(const Emprestimo emprestimos[], int qtdEmprestimos,
                               const Livro livros[], int qtdLivros,
                               const Usuario usuarios[], int qtdUsuarios);

/* Menus do sistema */
void menuLivros(Livro livros[], int *qtdLivros);
void menuUsuarios(Usuario usuarios[], int *qtdUsuarios);
void menuEmprestimos(Livro livros[], int qtdLivros,
                     const Usuario usuarios[], int qtdUsuarios,
                     Emprestimo emprestimos[], int *qtdEmprestimos);
void menuRelatorios(const Livro livros[], int qtdLivros,
                    const Usuario usuarios[], int qtdUsuarios,
                    const Emprestimo emprestimos[], int qtdEmprestimos);

/* ============================================================================
 * FUNCAO PRINCIPAL (MAIN)
 * ============================================================================ */
int main(void) {
    Livro livros[MAX_LIVROS];
    Usuario usuarios[MAX_USUARIOS];
    Emprestimo emprestimos[MAX_EMPRESTIMOS];

    int qtdLivros = 0;
    int qtdUsuarios = 0;
    int qtdEmprestimos = 0;
    int opcao = 0;

    /* Inicializa os vetores de structs e carrega os dados persistidos */
    inicializarEstruturas(livros, &qtdLivros, usuarios, &qtdUsuarios, emprestimos, &qtdEmprestimos);
    carregarTodosDados(livros, &qtdLivros, usuarios, &qtdUsuarios, emprestimos, &qtdEmprestimos);

    do {
        limparTela();
        printf("============================================================\n");
        printf("        SISTEMA DE GERENCIAMENTO DE BIBLIOTECA (C)          \n");
        printf("============================================================\n");
        printf(" Registros carregados -> Livros: %d | Usuarios: %d | Emprestimos: %d\n",
               qtdLivros, qtdUsuarios, qtdEmprestimos);
        printf("------------------------------------------------------------\n");
        printf(" 1. Gerenciamento de livros\n");
        printf(" 2. Gerenciamento de usuarios\n");
        printf(" 3. Gerenciamento de emprestimos\n");
        printf(" 4. Relatorios e pesquisas\n");
        printf(" 5. Sair\n");
        printf("============================================================\n");
        printf(" Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            printf("\n [ERRO] Entrada invalida! Digite um numero de 1 a 5.\n");
            pausarTela();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1:
                menuLivros(livros, &qtdLivros);
                break;
            case 2:
                menuUsuarios(usuarios, &qtdUsuarios);
                break;
            case 3:
                menuEmprestimos(livros, qtdLivros, usuarios, qtdUsuarios, emprestimos, &qtdEmprestimos);
                break;
            case 4:
                menuRelatorios(livros, qtdLivros, usuarios, qtdUsuarios, emprestimos, qtdEmprestimos);
                break;
            case 5:
                salvarTodosDados(livros, qtdLivros, usuarios, qtdUsuarios, emprestimos, qtdEmprestimos);
                printf("\n Dados salvos com sucesso. Encerrando o sistema...\n");
                break;
            default:
                printf("\n [AVISO] Opcao invalida! Escolha entre 1 e 5.\n");
                pausarTela();
                break;
        }
    } while (opcao != 5);

    return 0;
}

/* ============================================================================
 * IMPLEMENTACAO DAS FUNCOES UTILITARIAS DE ENTRADA, TEXTO E DATAS
 * ============================================================================ */

/* Limpa caracteres residuais do buffer de entrada padrao (stdin) */
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Descarta caracteres ate encontrar quebra de linha ou fim de arquivo */
    }
}

/* Le uma string com espacos de forma segura usando fgets */
void lerString(char *destino, int tamanhoMax) {
    if (fgets(destino, tamanhoMax, stdin) != NULL) {
        size_t len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n') {
            destino[len - 1] = '\0';
        } else {
            /* Se o usuario digitou alem do limite, limpa o restante do buffer */
            limparBuffer();
        }
    } else {
        destino[0] = '\0';
    }
}

/* Remove caracteres de quebra de linha (\r ou \n) ao ler linhas de arquivos */
void removerQuebraLinha(char *str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[len - 1] = '\0';
        len--;
    }
}

/* Converte uma string para letras minusculas para comparacoes sem distincao de caixa */
void converterMinusculo(const char *origem, char *destino) {
    int i = 0;
    while (origem[i] != '\0') {
        destino[i] = (char)tolower((unsigned char)origem[i]);
        i++;
    }
    destino[i] = '\0';
}

/* Verifica se 'busca' esta contida em 'texto' ignorando maiusculas e minusculas */
int contemTextoIgnorandoCaso(const char *texto, const char *busca) {
    char textoMin[256];
    char buscaMin[256];

    strncpy(textoMin, texto, sizeof(textoMin) - 1);
    textoMin[sizeof(textoMin) - 1] = '\0';

    strncpy(buscaMin, busca, sizeof(buscaMin) - 1);
    buscaMin[sizeof(buscaMin) - 1] = '\0';

    converterMinusculo(textoMin, textoMin);
    converterMinusculo(buscaMin, buscaMin);

    if (strstr(textoMin, buscaMin) != NULL) {
        return 1;
    }
    return 0;
}

/* Pausa a execucao aguardando o usuario pressionar ENTER */
void pausarTela(void) {
    printf("\n Pressione ENTER para continuar...");
    getchar();
}

/* Limpa a tela do console de forma compativel com Windows (Dev-C++) e Linux */
void limparTela(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\n------------------------------------------------------------\n");
#endif
}

/* Verifica se um ano e bissexto */
int ehAnoBissexto(int ano) {
    if ((ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0)) {
        return 1;
    }
    return 0;
}

/* Retorna a quantidade de dias validos de um mes em determinado ano */
int diasNoMes(int mes, int ano) {
    int diasPorMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes < 1 || mes > 12) {
        return 0;
    }
    if (mes == 2 && ehAnoBissexto(ano)) {
        return 29;
    }
    return diasPorMes[mes - 1];
}

/* Valida se uma estrutura Data representa uma data real do calendario */
int validarData(Data d) {
    int maxDias;
    if (d.ano < 1900 || d.ano > 2100) {
        return 0;
    }
    if (d.mes < 1 || d.mes > 12) {
        return 0;
    }
    maxDias = diasNoMes(d.mes, d.ano);
    if (d.dia < 1 || d.dia > maxDias) {
        return 0;
    }
    return 1;
}

/* Solicita ao operador uma data valida no formato DD MM AAAA */
Data lerDataValida(const char *mensagem) {
    Data d;
    int valido = 0;

    do {
        printf("%s (DD MM AAAA): ", mensagem);
        if (scanf("%d %d %d", &d.dia, &d.mes, &d.ano) != 3) {
            limparBuffer();
            printf(" [ERRO] Formato invalido! Informe dia, mes e ano separados por espaco.\n");
        } else {
            limparBuffer();
            if (validarData(d)) {
                valido = 1;
            } else {
                printf(" [ERRO] Data inexistente! Verifique o dia, mes e ano informados.\n");
            }
        }
    } while (!valido);

    return d;
}

/* Soma uma quantidade de dias a uma data, ajustando mudancas de mes e ano */
Data adicionarDiasData(Data d, int dias) {
    Data resultado = d;
    int i;

    for (i = 0; i < dias; i++) {
        resultado.dia++;
        if (resultado.dia > diasNoMes(resultado.mes, resultado.ano)) {
            resultado.dia = 1;
            resultado.mes++;
            if (resultado.mes > 12) {
                resultado.mes = 1;
                resultado.ano++;
            }
        }
    }
    return resultado;
}

/* Converte uma data para um numero sequencial de dias para comparacao */
long dataParaDiasAbsolutos(Data d) {
    long totalDias = 0;
    int a, m;

    for (a = 1900; a < d.ano; a++) {
        totalDias += ehAnoBissexto(a) ? 366 : 365;
    }
    for (m = 1; m < d.mes; m++) {
        totalDias += diasNoMes(m, d.ano);
    }
    totalDias += d.dia;

    return totalDias;
}

/* Calcula quantos dias de atraso existem entre dataPrevista e dataAtual */
int calcularDiasAtraso(Data dataPrevista, Data dataAtual) {
    long diasPrevisto = dataParaDiasAbsolutos(dataPrevista);
    long diasAtual = dataParaDiasAbsolutos(dataAtual);

    if (diasAtual > diasPrevisto) {
        return (int)(diasAtual - diasPrevisto);
    }
    return 0;
}

/* ============================================================================
 * IMPLEMENTACAO DAS FUNCOES DE INICIALIZACAO E MANIPULACAO DE ARQUIVOS
 * ============================================================================ */

/* Inicializa os vetores de structs com valores padrao seguros */
void inicializarEstruturas(Livro livros[], int *qtdLivros,
                           Usuario usuarios[], int *qtdUsuarios,
                           Emprestimo emprestimos[], int *qtdEmprestimos) {
    int i;
    *qtdLivros = 0;
    *qtdUsuarios = 0;
    *qtdEmprestimos = 0;

    for (i = 0; i < MAX_LIVROS; i++) {
        livros[i].codigo = 0;
        livros[i].titulo[0] = '\0';
        livros[i].autor[0] = '\0';
        livros[i].editora[0] = '\0';
        livros[i].anoPublicacao = 0;
        livros[i].exemplaresDisponiveis = 0;
        strcpy(livros[i].status, "Disponivel");
    }

    for (i = 0; i < MAX_USUARIOS; i++) {
        usuarios[i].matricula = 0;
        usuarios[i].nome[0] = '\0';
        usuarios[i].curso[0] = '\0';
        usuarios[i].telefone[0] = '\0';
        usuarios[i].dataCadastro.dia = 1;
        usuarios[i].dataCadastro.mes = 1;
        usuarios[i].dataCadastro.ano = 2000;
    }

    for (i = 0; i < MAX_EMPRESTIMOS; i++) {
        emprestimos[i].codigo = 0;
        emprestimos[i].matriculaUsuario = 0;
        emprestimos[i].codigoLivro = 0;
        emprestimos[i].dataEmprestimo.dia = 1;
        emprestimos[i].dataEmprestimo.mes = 1;
        emprestimos[i].dataEmprestimo.ano = 2000;
        emprestimos[i].dataPrevistaDevolucao.dia = 8;
        emprestimos[i].dataPrevistaDevolucao.mes = 1;
        emprestimos[i].dataPrevistaDevolucao.ano = 2000;
        strcpy(emprestimos[i].status, "Devolvido");
    }
}

/* Atualiza o status do livro com base na quantidade de exemplares disponiveis */
void atualizarStatusLivro(Livro *livro) {
    if (livro->exemplaresDisponiveis > 0) {
        strcpy(livro->status, "Disponivel");
    } else {
        strcpy(livro->status, "Emprestado");
    }
}

/* Cria uma copia de seguranca (backup) antes de sobrescrever o arquivo principal */
void criarBackupArquivo(const char *origem, const char *destino) {
    FILE *fOrigem = fopen(origem, "r");
    FILE *fDestino;
    int ch;

    /* Se o arquivo original ainda nao existe, nao ha o que copiar */
    if (fOrigem == NULL) {
        return;
    }

    fDestino = fopen(destino, "w");
    if (fDestino == NULL) {
        printf(" [AVISO] Nao foi possivel criar o arquivo de backup '%s'.\n", destino);
        fclose(fOrigem);
        return;
    }

    while ((ch = fgetc(fOrigem)) != EOF) {
        fputc(ch, fDestino);
    }

    fclose(fOrigem);
    fclose(fDestino);
}

/* Salva todos os livros no arquivo livros.txt (apos gerar livros_backup.txt) */
void salvarLivros(const Livro livros[], int qtdLivros) {
    FILE *fp;
    int i;

    criarBackupArquivo(ARQ_LIVROS, BKP_LIVROS);

    fp = fopen(ARQ_LIVROS, "w");
    if (fp == NULL) {
        printf(" [ERRO] Falha ao abrir '%s' para gravacao.\n", ARQ_LIVROS);
        return;
    }

    /* Separador utilizado: ';' (ponto e virgula) */
    for (i = 0; i < qtdLivros; i++) {
        fprintf(fp, "%d;%s;%s;%s;%d;%d;%s\n",
                livros[i].codigo,
                livros[i].titulo,
                livros[i].autor,
                livros[i].editora,
                livros[i].anoPublicacao,
                livros[i].exemplaresDisponiveis,
                livros[i].status);
    }

    fclose(fp);
}

/* Salva todos os usuarios no arquivo usuarios.txt (apos gerar usuarios_backup.txt) */
void salvarUsuarios(const Usuario usuarios[], int qtdUsuarios) {
    FILE *fp;
    int i;

    criarBackupArquivo(ARQ_USUARIOS, BKP_USUARIOS);

    fp = fopen(ARQ_USUARIOS, "w");
    if (fp == NULL) {
        printf(" [ERRO] Falha ao abrir '%s' para gravacao.\n", ARQ_USUARIOS);
        return;
    }

    for (i = 0; i < qtdUsuarios; i++) {
        fprintf(fp, "%d;%s;%s;%s;%d;%d;%d\n",
                usuarios[i].matricula,
                usuarios[i].nome,
                usuarios[i].curso,
                usuarios[i].telefone,
                usuarios[i].dataCadastro.dia,
                usuarios[i].dataCadastro.mes,
                usuarios[i].dataCadastro.ano);
    }

    fclose(fp);
}

/* Salva todos os emprestimos no arquivo emprestimos.txt (apos gerar emprestimos_backup.txt) */
void salvarEmprestimos(const Emprestimo emprestimos[], int qtdEmprestimos) {
    FILE *fp;
    int i;

    criarBackupArquivo(ARQ_EMPRESTIMOS, BKP_EMPRESTIMOS);

    fp = fopen(ARQ_EMPRESTIMOS, "w");
    if (fp == NULL) {
        printf(" [ERRO] Falha ao abrir '%s' para gravacao.\n", ARQ_EMPRESTIMOS);
        return;
    }

    for (i = 0; i < qtdEmprestimos; i++) {
        fprintf(fp, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%s\n",
                emprestimos[i].codigo,
                emprestimos[i].matriculaUsuario,
                emprestimos[i].codigoLivro,
                emprestimos[i].dataEmprestimo.dia,
                emprestimos[i].dataEmprestimo.mes,
                emprestimos[i].dataEmprestimo.ano,
                emprestimos[i].dataPrevistaDevolucao.dia,
                emprestimos[i].dataPrevistaDevolucao.mes,
                emprestimos[i].dataPrevistaDevolucao.ano,
                emprestimos[i].status);
    }

    fclose(fp);
}

/* Salva os tres arquivos de dados do sistema */
void salvarTodosDados(const Livro livros[], int qtdLivros,
                      const Usuario usuarios[], int qtdUsuarios,
                      const Emprestimo emprestimos[], int qtdEmprestimos) {
    salvarLivros(livros, qtdLivros);
    salvarUsuarios(usuarios, qtdUsuarios);
    salvarEmprestimos(emprestimos, qtdEmprestimos);
}

/* Carrega os livros do arquivo livros.txt na inicializacao */
void carregarLivros(Livro livros[], int *qtdLivros) {
    FILE *fp = fopen(ARQ_LIVROS, "r");
    char linha[512];
    Livro temp;

    *qtdLivros = 0;
    if (fp == NULL) {
        /* Arquivo ainda nao existe: inicia normalmente sem erros */
        return;
    }

    while (fgets(linha, sizeof(linha), fp) != NULL && *qtdLivros < MAX_LIVROS) {
        removerQuebraLinha(linha);
        if (strlen(linha) == 0) {
            continue;
        }
        if (sscanf(linha, "%d;%100[^;];%80[^;];%60[^;];%d;%d;%19[^;]",
                   &temp.codigo,
                   temp.titulo,
                   temp.autor,
                   temp.editora,
                   &temp.anoPublicacao,
                   &temp.exemplaresDisponiveis,
                   temp.status) == 7) {
            atualizarStatusLivro(&temp);
            livros[*qtdLivros] = temp;
            (*qtdLivros)++;
        }
    }

    fclose(fp);
}

/* Carrega os usuarios do arquivo usuarios.txt na inicializacao */
void carregarUsuarios(Usuario usuarios[], int *qtdUsuarios) {
    FILE *fp = fopen(ARQ_USUARIOS, "r");
    char linha[512];
    Usuario temp;

    *qtdUsuarios = 0;
    if (fp == NULL) {
        return;
    }

    while (fgets(linha, sizeof(linha), fp) != NULL && *qtdUsuarios < MAX_USUARIOS) {
        removerQuebraLinha(linha);
        if (strlen(linha) == 0) {
            continue;
        }
        if (sscanf(linha, "%d;%100[^;];%50[^;];%15[^;];%d;%d;%d",
                   &temp.matricula,
                   temp.nome,
                   temp.curso,
                   temp.telefone,
                   &temp.dataCadastro.dia,
                   &temp.dataCadastro.mes,
                   &temp.dataCadastro.ano) == 7) {
            usuarios[*qtdUsuarios] = temp;
            (*qtdUsuarios)++;
        }
    }

    fclose(fp);
}

/* Carrega os emprestimos do arquivo emprestimos.txt na inicializacao */
void carregarEmprestimos(Emprestimo emprestimos[], int *qtdEmprestimos) {
    FILE *fp = fopen(ARQ_EMPRESTIMOS, "r");
    char linha[512];
    Emprestimo temp;

    *qtdEmprestimos = 0;
    if (fp == NULL) {
        return;
    }

    while (fgets(linha, sizeof(linha), fp) != NULL && *qtdEmprestimos < MAX_EMPRESTIMOS) {
        removerQuebraLinha(linha);
        if (strlen(linha) == 0) {
            continue;
        }
        if (sscanf(linha, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%14[^;]",
                   &temp.codigo,
                   &temp.matriculaUsuario,
                   &temp.codigoLivro,
                   &temp.dataEmprestimo.dia,
                   &temp.dataEmprestimo.mes,
                   &temp.dataEmprestimo.ano,
                   &temp.dataPrevistaDevolucao.dia,
                   &temp.dataPrevistaDevolucao.mes,
                   &temp.dataPrevistaDevolucao.ano,
                   temp.status) == 10) {
            emprestimos[*qtdEmprestimos] = temp;
            (*qtdEmprestimos)++;
        }
    }

    fclose(fp);
}

/* Carrega os tres arquivos de dados do sistema */
void carregarTodosDados(Livro livros[], int *qtdLivros,
                        Usuario usuarios[], int *qtdUsuarios,
                        Emprestimo emprestimos[], int *qtdEmprestimos) {
    carregarLivros(livros, qtdLivros);
    carregarUsuarios(usuarios, qtdUsuarios);
    carregarEmprestimos(emprestimos, qtdEmprestimos);
}

/* ============================================================================
 * FUNCOES AUXILIARES DE BUSCA POR INDICE
 * ============================================================================ */

int buscarIndiceLivroPorCodigo(const Livro livros[], int qtdLivros, int codigo) {
    int i;
    for (i = 0; i < qtdLivros; i++) {
        if (livros[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

int buscarIndiceUsuarioPorMatricula(const Usuario usuarios[], int qtdUsuarios, int matricula) {
    int i;
    for (i = 0; i < qtdUsuarios; i++) {
        if (usuarios[i].matricula == matricula) {
            return i;
        }
    }
    return -1;
}

int buscarIndiceEmprestimoPorCodigo(const Emprestimo emprestimos[], int qtdEmprestimos, int codigo) {
    int i;
    for (i = 0; i < qtdEmprestimos; i++) {
        if (emprestimos[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

/* ============================================================================
 * IMPLEMENTACAO DAS FUNCOES DE GERENCIAMENTO DE LIVROS
 * ============================================================================ */

void cadastrarLivro(Livro livros[], int *qtdLivros) {
    Livro novo;

    limparTela();
    printf("============================================================\n");
    printf("                    CADASTRO DE LIVRO                       \n");
    printf("============================================================\n");

    if (*qtdLivros >= MAX_LIVROS) {
        printf(" [ERRO] Limite maximo de %d livros atingido!\n", MAX_LIVROS);
        pausarTela();
        return;
    }

    printf(" Codigo do livro (inteiro positivo): ");
    if (scanf("%d", &novo.codigo) != 1 || novo.codigo <= 0) {
        limparBuffer();
        printf(" [ERRO] Codigo invalido! Deve ser um numero inteiro positivo.\n");
        pausarTela();
        return;
    }
    limparBuffer();

    /* Regra 1: Nao permitir codigos de livros duplicados */
    if (buscarIndiceLivroPorCodigo(livros, *qtdLivros, novo.codigo) != -1) {
        printf(" [ERRO] Ja existe um livro cadastrado com o codigo %d!\n", novo.codigo);
        pausarTela();
        return;
    }

    printf(" Titulo (ate 100 caracteres): ");
    lerString(novo.titulo, sizeof(novo.titulo));
    if (strlen(novo.titulo) == 0 || strchr(novo.titulo, ';') != NULL) {
        printf(" [ERRO] Titulo invalido! Nao pode ser vazio nem conter ';'.\n");
        pausarTela();
        return;
    }

    printf(" Autor (ate 80 caracteres): ");
    lerString(novo.autor, sizeof(novo.autor));
    if (strlen(novo.autor) == 0 || strchr(novo.autor, ';') != NULL) {
        printf(" [ERRO] Autor invalido! Nao pode ser vazio nem conter ';'.\n");
        pausarTela();
        return;
    }

    printf(" Editora (ate 60 caracteres): ");
    lerString(novo.editora, sizeof(novo.editora));
    if (strlen(novo.editora) == 0 || strchr(novo.editora, ';') != NULL) {
        printf(" [ERRO] Editora invalida! Nao pode ser vazia nem conter ';'.\n");
        pausarTela();
        return;
    }

    printf(" Ano de publicacao: ");
    if (scanf("%d", &novo.anoPublicacao) != 1 || novo.anoPublicacao < 1000 || novo.anoPublicacao > 2100) {
        limparBuffer();
        printf(" [ERRO] Ano de publicacao invalido!\n");
        pausarTela();
        return;
    }
    limparBuffer();

    printf(" Numero de exemplares disponiveis: ");
    if (scanf("%d", &novo.exemplaresDisponiveis) != 1 || novo.exemplaresDisponiveis < 0) {
        limparBuffer();
        printf(" [ERRO] Quantidade de exemplares invalida! Informe 0 ou mais.\n");
        pausarTela();
        return;
    }
    limparBuffer();

    atualizarStatusLivro(&novo);

    livros[*qtdLivros] = novo;
    (*qtdLivros)++;

    /* Salva automaticamente no arquivo e cria backup */
    salvarLivros(livros, *qtdLivros);

    printf("\n [SUCESSO] Livro '%s' cadastrado e salvo com sucesso!\n", novo.titulo);
    pausarTela();
}

void exibirLivro(Livro l) {
    printf("------------------------------------------------------------\n");
    printf(" Codigo      : %d\n", l.codigo);
    printf(" Titulo      : %s\n", l.titulo);
    printf(" Autor       : %s\n", l.autor);
    printf(" Editora     : %s\n", l.editora);
    printf(" Ano         : %d\n", l.anoPublicacao);
    printf(" Disponiveis : %d exemplar(es)\n", l.exemplaresDisponiveis);
    printf(" Status      : %s\n", l.status);
}

void listarLivros(const Livro livros[], int qtdLivros) {
    int i;

    limparTela();
    printf("============================================================\n");
    printf("               LISTA DE LIVROS CADASTRADOS                  \n");
    printf("============================================================\n");

    if (qtdLivros == 0) {
        printf(" Nenhum livro cadastrado no sistema.\n");
        pausarTela();
        return;
    }

    for (i = 0; i < qtdLivros; i++) {
        exibirLivro(livros[i]);
    }
    printf("------------------------------------------------------------\n");
    printf(" Total de titulos cadastrados: %d\n", qtdLivros);
    pausarTela();
}

void pesquisarLivroPorCodigo(const Livro livros[], int qtdLivros) {
    int codigo, idx;

    limparTela();
    printf("============================================================\n");
    printf("               PESQUISAR LIVRO POR CODIGO                   \n");
    printf("============================================================\n");

    if (qtdLivros == 0) {
        printf(" Nenhum livro cadastrado no sistema.\n");
        pausarTela();
        return;
    }

    printf(" Informe o codigo do livro: ");
    if (scanf("%d", &codigo) != 1) {
        limparBuffer();
        printf(" [ERRO] Codigo invalido!\n");
        pausarTela();
        return;
    }
    limparBuffer();

    idx = buscarIndiceLivroPorCodigo(livros, qtdLivros, codigo);
    if (idx != -1) {
        exibirLivro(livros[idx]);
        printf("------------------------------------------------------------\n");
    } else {
        printf("\n [AVISO] Nenhum livro encontrado com o codigo %d.\n", codigo);
    }
    pausarTela();
}

void pesquisarLivroPorTitulo(const Livro livros[], int qtdLivros) {
    char termo[101];
    int i, encontrados = 0;

    limparTela();
    printf("============================================================\n");
    printf("               PESQUISAR LIVRO POR TITULO                   \n");
    printf("============================================================\n");

    if (qtdLivros == 0) {
        printf(" Nenhum livro cadastrado no sistema.\n");
        pausarTela();
        return;
    }

    printf(" Informe o titulo (ou parte dele): ");
    lerString(termo, sizeof(termo));

    for (i = 0; i < qtdLivros; i++) {
        if (contemTextoIgnorandoCaso(livros[i].titulo, termo)) {
            exibirLivro(livros[i]);
            encontrados++;
        }
    }

    printf("------------------------------------------------------------\n");
    printf(" Total de livros encontrados: %d\n", encontrados);
    pausarTela();
}

void pesquisarLivroPorAutor(const Livro livros[], int qtdLivros) {
    char termo[81];
    int i, encontrados = 0;

    limparTela();
    printf("============================================================\n");
    printf("                PESQUISAR LIVRO POR AUTOR                   \n");
    printf("============================================================\n");

    if (qtdLivros == 0) {
        printf(" Nenhum livro cadastrado no sistema.\n");
        pausarTela();
        return;
    }

    printf(" Informe o nome do autor (ou parte dele): ");
    lerString(termo, sizeof(termo));

    for (i = 0; i < qtdLivros; i++) {
        if (contemTextoIgnorandoCaso(livros[i].autor, termo)) {
            exibirLivro(livros[i]);
            encontrados++;
        }
    }

    printf("------------------------------------------------------------\n");
    printf(" Total de livros encontrados: %d\n", encontrados);
    pausarTela();
}

/* Busca avancada com multiplos criterios (Titulo, Autor, Ano e Disponibilidade) */
void buscaAvancadaLivros(const Livro livros[], int qtdLivros) {
    char filtroTitulo[101];
    char filtroAutor[81];
    int filtroAno = 0;
    int apenasDisponiveis = 0;
    int i, encontrados = 0;

    limparTela();
    printf("============================================================\n");
    printf("             BUSCA AVANCADA DE LIVROS (MULTIPLOS)           \n");
    printf("============================================================\n");

    if (qtdLivros == 0) {
        printf(" Nenhum livro cadastrado no sistema.\n");
        pausarTela();
        return;
    }

    printf(" Preencha os filtros desejados (deixe vazio ou 0 para ignorar):\n");
    printf(" 1. Parte do titulo: ");
    lerString(filtroTitulo, sizeof(filtroTitulo));

    printf(" 2. Parte do autor: ");
    lerString(filtroAutor, sizeof(filtroAutor));

    printf(" 3. Ano de publicacao (0 para todos): ");
    if (scanf("%d", &filtroAno) != 1) {
        limparBuffer();
        filtroAno = 0;
    } else {
        limparBuffer();
    }

    printf(" 4. Somente com exemplares disponiveis? (1-Sim / 0-Nao): ");
    if (scanf("%d", &apenasDisponiveis) != 1) {
        limparBuffer();
        apenasDisponiveis = 0;
    } else {
        limparBuffer();
    }

    for (i = 0; i < qtdLivros; i++) {
        int corresponde = 1;

        if (strlen(filtroTitulo) > 0 && !contemTextoIgnorandoCaso(livros[i].titulo, filtroTitulo)) {
            corresponde = 0;
        }
        if (corresponde && strlen(filtroAutor) > 0 && !contemTextoIgnorandoCaso(livros[i].autor, filtroAutor)) {
            corresponde = 0;
        }
        if (corresponde && filtroAno > 0 && livros[i].anoPublicacao != filtroAno) {
            corresponde = 0;
        }
        if (corresponde && apenasDisponiveis == 1 && livros[i].exemplaresDisponiveis <= 0) {
            corresponde = 0;
        }

        if (corresponde) {
            exibirLivro(livros[i]);
            encontrados++;
        }
    }

    printf("------------------------------------------------------------\n");
    printf(" Total de resultados na busca avancada: %d\n", encontrados);
    pausarTela();
}

/* ============================================================================
 * IMPLEMENTACAO DAS FUNCOES DE GERENCIAMENTO DE USUARIOS
 * ============================================================================ */

void cadastrarUsuario(Usuario usuarios[], int *qtdUsuarios) {
    Usuario novo;

    limparTela();
    printf("============================================================\n");
    printf("                   CADASTRO DE USUARIO                      \n");
    printf("============================================================\n");

    if (*qtdUsuarios >= MAX_USUARIOS) {
        printf(" [ERRO] Limite maximo de %d usuarios atingido!\n", MAX_USUARIOS);
        pausarTela();
        return;
    }

    printf(" Matricula do usuario (inteiro positivo): ");
    if (scanf("%d", &novo.matricula) != 1 || novo.matricula <= 0) {
        limparBuffer();
        printf(" [ERRO] Matricula invalida! Deve ser um numero inteiro positivo.\n");
        pausarTela();
        return;
    }
    limparBuffer();

    /* Regra 2: Nao permitir matriculas duplicadas */
    if (buscarIndiceUsuarioPorMatricula(usuarios, *qtdUsuarios, novo.matricula) != -1) {
        printf(" [ERRO] Ja existe um usuario cadastrado com a matricula %d!\n", novo.matricula);
        pausarTela();
        return;
    }

    printf(" Nome completo (ate 100 caracteres): ");
    lerString(novo.nome, sizeof(novo.nome));
    if (strlen(novo.nome) == 0 || strchr(novo.nome, ';') != NULL) {
        printf(" [ERRO] Nome invalido! Nao pode ser vazio nem conter ';'.\n");
        pausarTela();
        return;
    }

    printf(" Curso (ate 50 caracteres): ");
    lerString(novo.curso, sizeof(novo.curso));
    if (strlen(novo.curso) == 0 || strchr(novo.curso, ';') != NULL) {
        printf(" [ERRO] Curso invalido! Nao pode ser vazio nem conter ';'.\n");
        pausarTela();
        return;
    }

    printf(" Telefone (ate 15 caracteres): ");
    lerString(novo.telefone, sizeof(novo.telefone));
    if (strlen(novo.telefone) == 0 || strchr(novo.telefone, ';') != NULL) {
        printf(" [ERRO] Telefone invalido! Nao pode ser vazio nem conter ';'.\n");
        pausarTela();
        return;
    }

    novo.dataCadastro = lerDataValida(" Data de cadastro");

    usuarios[*qtdUsuarios] = novo;
    (*qtdUsuarios)++;

    /* Salva automaticamente no arquivo e cria backup */
    salvarUsuarios(usuarios, *qtdUsuarios);

    printf("\n [SUCESSO] Usuario '%s' cadastrado e salvo com sucesso!\n", novo.nome);
    pausarTela();
}

void exibirUsuario(Usuario u) {
    printf("------------------------------------------------------------\n");
    printf(" Matricula     : %d\n", u.matricula);
    printf(" Nome completo : %s\n", u.nome);
    printf(" Curso         : %s\n", u.curso);
    printf(" Telefone      : %s\n", u.telefone);
    printf(" Data Cadastro : %02d/%02d/%04d\n",
           u.dataCadastro.dia, u.dataCadastro.mes, u.dataCadastro.ano);
}

void listarUsuarios(const Usuario usuarios[], int qtdUsuarios) {
    int i;

    limparTela();
    printf("============================================================\n");
    printf("              LISTA DE USUARIOS CADASTRADOS                 \n");
    printf("============================================================\n");

    if (qtdUsuarios == 0) {
        printf(" Nenhum usuario cadastrado no sistema.\n");
        pausarTela();
        return;
    }

    for (i = 0; i < qtdUsuarios; i++) {
        exibirUsuario(usuarios[i]);
    }
    printf("------------------------------------------------------------\n");
    printf(" Total de usuarios cadastrados: %d\n", qtdUsuarios);
    pausarTela();
}

void pesquisarUsuarioPorMatricula(const Usuario usuarios[], int qtdUsuarios) {
    int matricula, idx;

    limparTela();
    printf("============================================================\n");
    printf("             PESQUISAR USUARIO POR MATRICULA                \n");
    printf("============================================================\n");

    if (qtdUsuarios == 0) {
        printf(" Nenhum usuario cadastrado no sistema.\n");
        pausarTela();
        return;
    }

    printf(" Informe a matricula do usuario: ");
    if (scanf("%d", &matricula) != 1) {
        limparBuffer();
        printf(" [ERRO] Matricula invalida!\n");
        pausarTela();
        return;
    }
    limparBuffer();

    idx = buscarIndiceUsuarioPorMatricula(usuarios, qtdUsuarios, matricula);
    if (idx != -1) {
        exibirUsuario(usuarios[idx]);
        printf("------------------------------------------------------------\n");
    } else {
        printf("\n [AVISO] Nenhum usuario encontrado com a matricula %d.\n", matricula);
    }
    pausarTela();
}

void pesquisarUsuarioPorNome(const Usuario usuarios[], int qtdUsuarios) {
    char termo[101];
    int i, encontrados = 0;

    limparTela();
    printf("============================================================\n");
    printf("               PESQUISAR USUARIO POR NOME                   \n");
    printf("============================================================\n");

    if (qtdUsuarios == 0) {
        printf(" Nenhum usuario cadastrado no sistema.\n");
        pausarTela();
        return;
    }

    printf(" Informe o nome do usuario (ou parte dele): ");
    lerString(termo, sizeof(termo));

    for (i = 0; i < qtdUsuarios; i++) {
        if (contemTextoIgnorandoCaso(usuarios[i].nome, termo)) {
            exibirUsuario(usuarios[i]);
            encontrados++;
        }
    }

    printf("------------------------------------------------------------\n");
    printf(" Total de usuarios encontrados: %d\n", encontrados);
    pausarTela();
}

/* ============================================================================
 * IMPLEMENTACAO DAS FUNCOES DE GERENCIAMENTO DE EMPRESTIMOS
 * ============================================================================ */

int gerarProximoCodigoEmprestimo(const Emprestimo emprestimos[], int qtdEmprestimos) {
    int i, maior = 0;
    for (i = 0; i < qtdEmprestimos; i++) {
        if (emprestimos[i].codigo > maior) {
            maior = emprestimos[i].codigo;
        }
    }
    return maior + 1;
}

void realizarEmprestimo(Livro livros[], int qtdLivros,
                        const Usuario usuarios[], int qtdUsuarios,
                        Emprestimo emprestimos[], int *qtdEmprestimos) {
    int matricula, codigoLivro;
    int idxUsuario, idxLivro;
    Emprestimo novo;

    limparTela();
    printf("============================================================\n");
    printf("                   REALIZAR EMPRESTIMO                      \n");
    printf("============================================================\n");

    if (*qtdEmprestimos >= MAX_EMPRESTIMOS) {
        printf(" [ERRO] Limite maximo de %d emprestimos atingido!\n", MAX_EMPRESTIMOS);
        pausarTela();
        return;
    }

    printf(" Informe a matricula do usuario: ");
    if (scanf("%d", &matricula) != 1) {
        limparBuffer();
        printf(" [ERRO] Matricula invalida!\n");
        pausarTela();
        return;
    }
    limparBuffer();

    /* Regra 3: Nao permitir emprestimos para usuarios inexistentes */
    idxUsuario = buscarIndiceUsuarioPorMatricula(usuarios, qtdUsuarios, matricula);
    if (idxUsuario == -1) {
        printf(" [ERRO] Usuario com matricula %d nao encontrado!\n", matricula);
        pausarTela();
        return;
    }

    printf(" Informe o codigo do livro: ");
    if (scanf("%d", &codigoLivro) != 1) {
        limparBuffer();
        printf(" [ERRO] Codigo do livro invalido!\n");
        pausarTela();
        return;
    }
    limparBuffer();

    /* Regra 4: Nao permitir emprestimos de livros inexistentes */
    idxLivro = buscarIndiceLivroPorCodigo(livros, qtdLivros, codigoLivro);
    if (idxLivro == -1) {
        printf(" [ERRO] Livro com codigo %d nao encontrado!\n", codigoLivro);
        pausarTela();
        return;
    }

    /* Regra 5: Nao permitir emprestimos quando nao houver exemplares disponiveis */
    if (livros[idxLivro].exemplaresDisponiveis <= 0) {
        printf(" [ERRO] O livro '%s' nao possui exemplares disponiveis no momento!\n",
               livros[idxLivro].titulo);
        pausarTela();
        return;
    }

    novo.codigo = gerarProximoCodigoEmprestimo(emprestimos, *qtdEmprestimos);
    novo.matriculaUsuario = matricula;
    novo.codigoLivro = codigoLivro;
    novo.dataEmprestimo = lerDataValida(" Data do emprestimo");

    /* Regra 10: Calcular automaticamente devolucao prevista (7 dias apos emprestimo) */
    novo.dataPrevistaDevolucao = adicionarDiasData(novo.dataEmprestimo, PRAZO_EMPRESTIMO_DIAS);
    strcpy(novo.status, "Ativo");

    /* Regra 6: Diminuir em 1 unidade a quantidade disponivel e atualizar status */
    livros[idxLivro].exemplaresDisponiveis--;
    atualizarStatusLivro(&livros[idxLivro]);

    emprestimos[*qtdEmprestimos] = novo;
    (*qtdEmprestimos)++;

    /* Regra 15: Salvar automaticamente as alteracoes nos arquivos */
    salvarLivros(livros, qtdLivros);
    salvarEmprestimos(emprestimos, *qtdEmprestimos);

    printf("\n [SUCESSO] Emprestimo realizado com sucesso!\n");
    printf(" Codigo do Emprestimo : %d\n", novo.codigo);
    printf(" Usuario              : %s (Mat: %d)\n", usuarios[idxUsuario].nome, matricula);
    printf(" Livro                : %s (Cod: %d)\n", livros[idxLivro].titulo, codigoLivro);
    printf(" Data Emprestimo      : %02d/%02d/%04d\n",
           novo.dataEmprestimo.dia, novo.dataEmprestimo.mes, novo.dataEmprestimo.ano);
    printf(" Devolucao Prevista   : %02d/%02d/%04d\n",
           novo.dataPrevistaDevolucao.dia, novo.dataPrevistaDevolucao.mes, novo.dataPrevistaDevolucao.ano);
    printf(" Exemplares Restantes : %d\n", livros[idxLivro].exemplaresDisponiveis);

    pausarTela();
}

void realizarDevolucao(Livro livros[], int qtdLivros,
                       Emprestimo emprestimos[], int qtdEmprestimos) {
    int codigoEmp, idxEmp, idxLivro;

    limparTela();
    printf("============================================================\n");
    printf("                    REALIZAR DEVOLUCAO                      \n");
    printf("============================================================\n");

    if (qtdEmprestimos == 0) {
        printf(" Nenhum emprestimo registrado no sistema.\n");
        pausarTela();
        return;
    }

    printf(" Informe o codigo do emprestimo: ");
    if (scanf("%d", &codigoEmp) != 1) {
        limparBuffer();
        printf(" [ERRO] Codigo invalido!\n");
        pausarTela();
        return;
    }
    limparBuffer();

    idxEmp = buscarIndiceEmprestimoPorCodigo(emprestimos, qtdEmprestimos, codigoEmp);
    if (idxEmp == -1) {
        printf(" [ERRO] Emprestimo com codigo %d nao encontrado!\n", codigoEmp);
        pausarTela();
        return;
    }

    /* Regra 8: Nao permitir devolver um emprestimo ja devolvido */
    if (strcmp(emprestimos[idxEmp].status, "Devolvido") == 0) {
        printf(" [AVISO] Este emprestimo (Codigo %d) ja foi devolvido anteriormente!\n", codigoEmp);
        pausarTela();
        return;
    }

    /* Regra 13: Manter o historico do emprestimo alterando apenas o status */
    strcpy(emprestimos[idxEmp].status, "Devolvido");

    /* Regra 7: Aumentar em 1 unidade a quantidade disponivel do livro */
    idxLivro = buscarIndiceLivroPorCodigo(livros, qtdLivros, emprestimos[idxEmp].codigoLivro);
    if (idxLivro != -1) {
        livros[idxLivro].exemplaresDisponiveis++;
        atualizarStatusLivro(&livros[idxLivro]);
    }

    salvarLivros(livros, qtdLivros);
    salvarEmprestimos(emprestimos, qtdEmprestimos);

    printf("\n [SUCESSO] Devolucao registrada com sucesso!\n");
    if (idxLivro != -1) {
        printf(" Livro '%s' agora possui %d exemplar(es) disponivel(is).\n",
               livros[idxLivro].titulo, livros[idxLivro].exemplaresDisponiveis);
    }
    pausarTela();
}

void listarEmprestimosAtivos(const Emprestimo emprestimos[], int qtdEmprestimos,
                             const Livro livros[], int qtdLivros,
                             const Usuario usuarios[], int qtdUsuarios) {
    int i, ativos = 0;

    limparTela();
    printf("============================================================\n");
    printf("                 LISTA DE EMPRESTIMOS ATIVOS                \n");
    printf("============================================================\n");

    for (i = 0; i < qtdEmprestimos; i++) {
        if (strcmp(emprestimos[i].status, "Ativo") == 0) {
            int idxU = buscarIndiceUsuarioPorMatricula(usuarios, qtdUsuarios, emprestimos[i].matriculaUsuario);
            int idxL = buscarIndiceLivroPorCodigo(livros, qtdLivros, emprestimos[i].codigoLivro);

            printf("------------------------------------------------------------\n");
            printf(" Cod. Emprestimo : %d | Status: %s\n", emprestimos[i].codigo, emprestimos[i].status);
            printf(" Usuario         : %d - %s\n",
                   emprestimos[i].matriculaUsuario,
                   (idxU != -1) ? usuarios[idxU].nome : "Desconhecido");
            printf(" Livro           : %d - %s\n",
                   emprestimos[i].codigoLivro,
                   (idxL != -1) ? livros[idxL].titulo : "Desconhecido");
            printf(" Data Emprestimo : %02d/%02d/%04d\n",
                   emprestimos[i].dataEmprestimo.dia,
                   emprestimos[i].dataEmprestimo.mes,
                   emprestimos[i].dataEmprestimo.ano);
            printf(" Prev. Devolucao : %02d/%02d/%04d\n",
                   emprestimos[i].dataPrevistaDevolucao.dia,
                   emprestimos[i].dataPrevistaDevolucao.mes,
                   emprestimos[i].dataPrevistaDevolucao.ano);
            ativos++;
        }
    }

    if (ativos == 0) {
        printf(" Nenhum emprestimo ativo no momento.\n");
    } else {
        printf("------------------------------------------------------------\n");
        printf(" Total de emprestimos ativos: %d\n", ativos);
    }
    pausarTela();
}

void renovarEmprestimo(Emprestimo emprestimos[], int qtdEmprestimos) {
    int codigoEmp, idxEmp;
    Data novaData;

    limparTela();
    printf("============================================================\n");
    printf("                    RENOVAR EMPRESTIMO                      \n");
    printf("============================================================\n");

    if (qtdEmprestimos == 0) {
        printf(" Nenhum emprestimo registrado no sistema.\n");
        pausarTela();
        return;
    }

    printf(" Informe o codigo do emprestimo a renovar: ");
    if (scanf("%d", &codigoEmp) != 1) {
        limparBuffer();
        printf(" [ERRO] Codigo invalido!\n");
        pausarTela();
        return;
    }
    limparBuffer();

    idxEmp = buscarIndiceEmprestimoPorCodigo(emprestimos, qtdEmprestimos, codigoEmp);
    if (idxEmp == -1) {
        printf(" [ERRO] Emprestimo com codigo %d nao encontrado!\n", codigoEmp);
        pausarTela();
        return;
    }

    /* Regra 9: Nao permitir renovar emprestimos ja devolvidos */
    if (strcmp(emprestimos[idxEmp].status, "Devolvido") == 0) {
        printf(" [ERRO] Nao e possivel renovar um emprestimo ja devolvido!\n");
        pausarTela();
        return;
    }

    /* Regra 11: A renovacao deve acrescentar 7 dias a data prevista atual */
    novaData = adicionarDiasData(emprestimos[idxEmp].dataPrevistaDevolucao, PRAZO_EMPRESTIMO_DIAS);
    emprestimos[idxEmp].dataPrevistaDevolucao = novaData;

    salvarEmprestimos(emprestimos, qtdEmprestimos);

    printf("\n [SUCESSO] Emprestimo %d renovado por mais %d dias!\n", codigoEmp, PRAZO_EMPRESTIMO_DIAS);
    printf(" Nova data prevista de devolucao: %02d/%02d/%04d\n",
           novaData.dia, novaData.mes, novaData.ano);
    pausarTela();
}

void listarEmprestimosAtrasados(const Emprestimo emprestimos[], int qtdEmprestimos,
                                const Livro livros[], int qtdLivros,
                                const Usuario usuarios[], int qtdUsuarios) {
    Data dataAtual;
    int i, atrasados = 0;

    limparTela();
    printf("============================================================\n");
    printf("               LISTA DE EMPRESTIMOS ATRASADOS               \n");
    printf("============================================================\n");

    if (qtdEmprestimos == 0) {
        printf(" Nenhum emprestimo registrado no sistema.\n");
        pausarTela();
        return;
    }

    /* Regra 12: Comparar data prevista com a data atual informada pelo operador */
    dataAtual = lerDataValida(" Informe a data atual de referencia");

    for (i = 0; i < qtdEmprestimos; i++) {
        if (strcmp(emprestimos[i].status, "Ativo") == 0) {
            int diasAtraso = calcularDiasAtraso(emprestimos[i].dataPrevistaDevolucao, dataAtual);
            if (diasAtraso > 0) {
                int idxU = buscarIndiceUsuarioPorMatricula(usuarios, qtdUsuarios, emprestimos[i].matriculaUsuario);
                int idxL = buscarIndiceLivroPorCodigo(livros, qtdLivros, emprestimos[i].codigoLivro);

                printf("------------------------------------------------------------\n");
                printf(" Cod. Emprestimo : %d | Atraso: %d dia(s)\n", emprestimos[i].codigo, diasAtraso);
                printf(" Usuario         : %d - %s (Tel: %s)\n",
                       emprestimos[i].matriculaUsuario,
                       (idxU != -1) ? usuarios[idxU].nome : "Desconhecido",
                       (idxU != -1) ? usuarios[idxU].telefone : "N/A");
                printf(" Livro           : %d - %s\n",
                       emprestimos[i].codigoLivro,
                       (idxL != -1) ? livros[idxL].titulo : "Desconhecido");
                printf(" Prev. Devolucao : %02d/%02d/%04d\n",
                       emprestimos[i].dataPrevistaDevolucao.dia,
                       emprestimos[i].dataPrevistaDevolucao.mes,
                       emprestimos[i].dataPrevistaDevolucao.ano);
                atrasados++;
            }
        }
    }

    if (atrasados == 0) {
        printf("\n Nenhum emprestimo em atraso para a data %02d/%02d/%04d.\n",
               dataAtual.dia, dataAtual.mes, dataAtual.ano);
    } else {
        printf("------------------------------------------------------------\n");
        printf(" Total de emprestimos em atraso: %d\n", atrasados);
    }
    pausarTela();
}

/* ============================================================================
 * IMPLEMENTACAO DAS FUNCOES DE RELATORIOS
 * ============================================================================ */

void relatorioLivrosMaisEmprestados(const Livro livros[], int qtdLivros,
                                   const Emprestimo emprestimos[], int qtdEmprestimos) {
    int contagem[MAX_LIVROS];
    int indices[MAX_LIVROS];
    int i, j, tempIdx, tempCont;

    limparTela();
    printf("============================================================\n");
    printf("            RELATORIO DE LIVROS MAIS EMPRESTADOS            \n");
    printf("============================================================\n");

    if (qtdLivros == 0) {
        printf(" Nenhum livro cadastrado no sistema.\n");
        pausarTela();
        return;
    }

    /* Inicializa contagem e indices */
    for (i = 0; i < qtdLivros; i++) {
        contagem[i] = 0;
        indices[i] = i;
    }

    /* Conta quantas vezes cada livro aparece no historico de emprestimos */
    for (i = 0; i < qtdEmprestimos; i++) {
        int idxLivro = buscarIndiceLivroPorCodigo(livros, qtdLivros, emprestimos[i].codigoLivro);
        if (idxLivro != -1) {
            contagem[idxLivro]++;
        }
    }

    /* Ordena em ordem decrescente pelo total de emprestimos (Bubble Sort) */
    for (i = 0; i < qtdLivros - 1; i++) {
        for (j = 0; j < qtdLivros - 1 - i; j++) {
            if (contagem[j] < contagem[j + 1]) {
                tempCont = contagem[j];
                contagem[j] = contagem[j + 1];
                contagem[j + 1] = tempCont;

                tempIdx = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = tempIdx;
            }
        }
    }

    for (i = 0; i < qtdLivros; i++) {
        int idx = indices[i];
        printf(" %d. [Cod: %d] %s - Autor: %s | Total de Emprestimos: %d\n",
               i + 1,
               livros[idx].codigo,
               livros[idx].titulo,
               livros[idx].autor,
               contagem[i]);
    }
    printf("============================================================\n");
    pausarTela();
}

void relatorioUsuariosComAtraso(const Emprestimo emprestimos[], int qtdEmprestimos,
                                const Livro livros[], int qtdLivros,
                                const Usuario usuarios[], int qtdUsuarios) {
    Data dataAtual;
    int i, j, encontrados = 0;
    int usuarioJaListado[MAX_USUARIOS];

    limparTela();
    printf("============================================================\n");
    printf("        RELATORIO DE USUARIOS COM EMPRESTIMOS EM ATRASO     \n");
    printf("============================================================\n");

    if (qtdEmprestimos == 0 || qtdUsuarios == 0) {
        printf(" Dados insuficientes para gerar o relatorio.\n");
        pausarTela();
        return;
    }

    for (i = 0; i < MAX_USUARIOS; i++) {
        usuarioJaListado[i] = 0;
    }

    dataAtual = lerDataValida(" Informe a data atual de referencia");

    for (i = 0; i < qtdUsuarios; i++) {
        int qtdAtrasosUsuario = 0;

        for (j = 0; j < qtdEmprestimos; j++) {
            if (emprestimos[j].matriculaUsuario == usuarios[i].matricula &&
                strcmp(emprestimos[j].status, "Ativo") == 0) {
                int diasAtraso = calcularDiasAtraso(emprestimos[j].dataPrevistaDevolucao, dataAtual);
                if (diasAtraso > 0) {
                    int idxL;
                    if (qtdAtrasosUsuario == 0) {
                        printf("------------------------------------------------------------\n");
                        printf(" Usuario: %s (Matricula: %d | Curso: %s | Tel: %s)\n",
                               usuarios[i].nome,
                               usuarios[i].matricula,
                               usuarios[i].curso,
                               usuarios[i].telefone);
                    }
                    idxL = buscarIndiceLivroPorCodigo(livros, qtdLivros, emprestimos[j].codigoLivro);
                    printf("   -> Emp. %d | Livro: %s | Previsto: %02d/%02d/%04d | Atraso: %d dia(s)\n",
                           emprestimos[j].codigo,
                           (idxL != -1) ? livros[idxL].titulo : "Desconhecido",
                           emprestimos[j].dataPrevistaDevolucao.dia,
                           emprestimos[j].dataPrevistaDevolucao.mes,
                           emprestimos[j].dataPrevistaDevolucao.ano,
                           diasAtraso);
                    qtdAtrasosUsuario++;
                }
            }
        }

        if (qtdAtrasosUsuario > 0 && !usuarioJaListado[i]) {
            usuarioJaListado[i] = 1;
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("\n Nenhum usuario possui emprestimos em atraso na data informada.\n");
    } else {
        printf("------------------------------------------------------------\n");
        printf(" Total de usuarios com pendencias em atraso: %d\n", encontrados);
    }
    pausarTela();
}

void relatorioGeralEmprestimos(const Emprestimo emprestimos[], int qtdEmprestimos,
                               const Livro livros[], int qtdLivros,
                               const Usuario usuarios[], int qtdUsuarios) {
    int i, ativos = 0, devolvidos = 0;

    limparTela();
    printf("============================================================\n");
    printf("           RELATORIO GERAL DE EMPRESTIMOS (HISTORICO)       \n");
    printf("============================================================\n");

    if (qtdEmprestimos == 0) {
        printf(" Nenhum emprestimo registrado no historico.\n");
        pausarTela();
        return;
    }

    for (i = 0; i < qtdEmprestimos; i++) {
        int idxU = buscarIndiceUsuarioPorMatricula(usuarios, qtdUsuarios, emprestimos[i].matriculaUsuario);
        int idxL = buscarIndiceLivroPorCodigo(livros, qtdLivros, emprestimos[i].codigoLivro);

        if (strcmp(emprestimos[i].status, "Ativo") == 0) {
            ativos++;
        } else {
            devolvidos++;
        }

        printf("------------------------------------------------------------\n");
        printf(" Cod: %d | Status: %-9s | Emprestimo: %02d/%02d/%04d | Prev: %02d/%02d/%04d\n",
               emprestimos[i].codigo,
               emprestimos[i].status,
               emprestimos[i].dataEmprestimo.dia,
               emprestimos[i].dataEmprestimo.mes,
               emprestimos[i].dataEmprestimo.ano,
               emprestimos[i].dataPrevistaDevolucao.dia,
               emprestimos[i].dataPrevistaDevolucao.mes,
               emprestimos[i].dataPrevistaDevolucao.ano);
        printf(" Usuario: %d (%s) | Livro: %d (%s)\n",
               emprestimos[i].matriculaUsuario,
               (idxU != -1) ? usuarios[idxU].nome : "Desconhecido",
               emprestimos[i].codigoLivro,
               (idxL != -1) ? livros[idxL].titulo : "Desconhecido");
    }

    printf("============================================================\n");
    printf(" Total Geral: %d | Ativos: %d | Devolvidos: %d\n",
           qtdEmprestimos, ativos, devolvidos);
    pausarTela();
}

/* ============================================================================
 * IMPLEMENTACAO DOS SUBMENUS DO SISTEMA
 * ============================================================================ */

void menuLivros(Livro livros[], int *qtdLivros) {
    int opcao = 0;

    do {
        limparTela();
        printf("============================================================\n");
        printf("                 GERENCIAMENTO DE LIVROS                    \n");
        printf("============================================================\n");
        printf(" 1. Cadastrar livro\n");
        printf(" 2. Listar livros\n");
        printf(" 3. Pesquisar livro por codigo\n");
        printf(" 4. Pesquisar livro por titulo\n");
        printf(" 5. Pesquisar livro por autor\n");
        printf(" 6. Busca avancada\n");
        printf(" 7. Voltar\n");
        printf("============================================================\n");
        printf(" Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            printf("\n [ERRO] Entrada invalida!\n");
            pausarTela();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1:
                cadastrarLivro(livros, qtdLivros);
                break;
            case 2:
                listarLivros(livros, *qtdLivros);
                break;
            case 3:
                pesquisarLivroPorCodigo(livros, *qtdLivros);
                break;
            case 4:
                pesquisarLivroPorTitulo(livros, *qtdLivros);
                break;
            case 5:
                pesquisarLivroPorAutor(livros, *qtdLivros);
                break;
            case 6:
                buscaAvancadaLivros(livros, *qtdLivros);
                break;
            case 7:
                break;
            default:
                printf("\n [AVISO] Opcao invalida!\n");
                pausarTela();
                break;
        }
    } while (opcao != 7);
}

void menuUsuarios(Usuario usuarios[], int *qtdUsuarios) {
    int opcao = 0;

    do {
        limparTela();
        printf("============================================================\n");
        printf("                GERENCIAMENTO DE USUARIOS                   \n");
        printf("============================================================\n");
        printf(" 1. Cadastrar usuario\n");
        printf(" 2. Listar usuarios\n");
        printf(" 3. Pesquisar por matricula\n");
        printf(" 4. Pesquisar por nome\n");
        printf(" 5. Voltar\n");
        printf("============================================================\n");
        printf(" Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            printf("\n [ERRO] Entrada invalida!\n");
            pausarTela();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1:
                cadastrarUsuario(usuarios, qtdUsuarios);
                break;
            case 2:
                listarUsuarios(usuarios, *qtdUsuarios);
                break;
            case 3:
                pesquisarUsuarioPorMatricula(usuarios, *qtdUsuarios);
                break;
            case 4:
                pesquisarUsuarioPorNome(usuarios, *qtdUsuarios);
                break;
            case 5:
                break;
            default:
                printf("\n [AVISO] Opcao invalida!\n");
                pausarTela();
                break;
        }
    } while (opcao != 5);
}

void menuEmprestimos(Livro livros[], int qtdLivros,
                     const Usuario usuarios[], int qtdUsuarios,
                     Emprestimo emprestimos[], int *qtdEmprestimos) {
    int opcao = 0;

    do {
        limparTela();
        printf("============================================================\n");
        printf("               GERENCIAMENTO DE EMPRESTIMOS                 \n");
        printf("============================================================\n");
        printf(" 1. Realizar emprestimo\n");
        printf(" 2. Realizar devolucao\n");
        printf(" 3. Listar emprestimos ativos\n");
        printf(" 4. Renovar emprestimo\n");
        printf(" 5. Listar emprestimos atrasados\n");
        printf(" 6. Voltar\n");
        printf("============================================================\n");
        printf(" Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            printf("\n [ERRO] Entrada invalida!\n");
            pausarTela();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1:
                realizarEmprestimo(livros, qtdLivros, usuarios, qtdUsuarios, emprestimos, qtdEmprestimos);
                break;
            case 2:
                realizarDevolucao(livros, qtdLivros, emprestimos, *qtdEmprestimos);
                break;
            case 3:
                listarEmprestimosAtivos(emprestimos, *qtdEmprestimos, livros, qtdLivros, usuarios, qtdUsuarios);
                break;
            case 4:
                renovarEmprestimo(emprestimos, *qtdEmprestimos);
                break;
            case 5:
                listarEmprestimosAtrasados(emprestimos, *qtdEmprestimos, livros, qtdLivros, usuarios, qtdUsuarios);
                break;
            case 6:
                break;
            default:
                printf("\n [AVISO] Opcao invalida!\n");
                pausarTela();
                break;
        }
    } while (opcao != 6);
}

void menuRelatorios(const Livro livros[], int qtdLivros,
                    const Usuario usuarios[], int qtdUsuarios,
                    const Emprestimo emprestimos[], int qtdEmprestimos) {
    int opcao = 0;

    do {
        limparTela();
        printf("============================================================\n");
        printf("                  RELATORIOS E PESQUISAS                    \n");
        printf("============================================================\n");
        printf(" 1. Relatorio de livros mais emprestados\n");
        printf(" 2. Relatorio de usuarios com emprestimos atrasados\n");
        printf(" 3. Relatorio geral de emprestimos\n");
        printf(" 4. Busca avancada de livros\n");
        printf(" 5. Voltar\n");
        printf("============================================================\n");
        printf(" Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            printf("\n [ERRO] Entrada invalida!\n");
            pausarTela();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1:
                relatorioLivrosMaisEmprestados(livros, qtdLivros, emprestimos, qtdEmprestimos);
                break;
            case 2:
                relatorioUsuariosComAtraso(emprestimos, qtdEmprestimos, livros, qtdLivros, usuarios, qtdUsuarios);
                break;
            case 3:
                relatorioGeralEmprestimos(emprestimos, qtdEmprestimos, livros, qtdLivros, usuarios, qtdUsuarios);
                break;
            case 4:
                buscaAvancadaLivros(livros, qtdLivros);
                break;
            case 5:
                break;
            default:
                printf("\n [AVISO] Opcao invalida!\n");
                pausarTela();
                break;
        }
    } while (opcao != 5);
}
