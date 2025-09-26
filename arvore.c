#include "arvore.h"

#define MAX_LINHA 256

bool adicionarTxtArvore(Arvore *arvore)
{
    if (arvore == NULL)
        return false;

    FILE *arquivo = fopen("in.txt", "r");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir arquivo.\n");
        return false;
    }

    Dirs *diretorios = obterDiretorio(arquivo);

    for (int j = 0; j < diretorios->qtdDir; ++j)
    {
        Dirs *final = separarDiretorios(diretorios->vetDir[j]);

        addDirArvore(arvore, final);
    }
    return true;
}

Dirs *obterDiretorio(FILE *arquivo)
{
    if (arquivo == NULL)
        return NULL;

    int numLinhas = 0;
    char aux;

    while ((aux = fgetc(arquivo)) != EOF)
        if (aux == '\n')
            ++numLinhas;

    fseek(arquivo, -1, SEEK_END);
    if (fgetc(arquivo) != '\n')
        ++numLinhas;

    rewind(arquivo);

    char **diretorios = (char **)malloc(numLinhas * sizeof(char *));
    if (diretorios == NULL)
        return NULL;

    for (int i = 0; i < numLinhas; ++i)
    {
        diretorios[i] = (char *)malloc(MAX_LINHA * sizeof(char));
        if (diretorios[i] == NULL)
        {
            for (int j = 0; j < i; j++)
                free(diretorios[j]);

            free(diretorios);
            return NULL;
        }
    }

    int linhaAtual = 0;
    char buffer[MAX_LINHA];

    while (fgets(buffer, MAX_LINHA, arquivo) != NULL && linhaAtual < numLinhas)
    {
        buffer[strcspn(buffer, "\n")] = '\0';
        strcpy(diretorios[linhaAtual], buffer);
        ++linhaAtual;
    }

    Dirs *resultado = (Dirs *)malloc(sizeof(Dirs));
    resultado->vetDir = diretorios;
    resultado->qtdDir = numLinhas;
    resultado->tamStr = MAX_LINHA;

    return resultado;
}

bool addDirArvore(Arvore *arvore, Dirs *diretorio)
{
    if (arvore == NULL)
        return false;

    Node *pai = arvore->raiz;

    for (int i = 0; i < diretorio->qtdDir; ++i)
    {
        addNode(pai, diretorio->vetDir[i]);
        pai = encontrarPasta(pai, diretorio->vetDir[i]);
    }
    
    return true;
}

Dirs *separarDiretorios(char *dir)
{
    if (dir == NULL)
        return NULL;

    int qtdBarras = 0, tamStr = 0;

    while (dir[tamStr] != '\0')
    {
        if (dir[tamStr] == '/')
            ++qtdBarras;
        ++tamStr;
    }

    char **vetDir = (char **)malloc((qtdBarras + 1) * sizeof(char *));
    if (vetDir == NULL)
        return NULL;

    for (int j = 0; j < qtdBarras + 1; ++j)
    {
        vetDir[j] = (char *)malloc(tamStr * sizeof(char));
        if (vetDir[j] == NULL)
        {
            for (int k = 0; k < j; ++k)
                free(vetDir[k]);
            free(vetDir);
            return NULL;
        }
    }

    int charAtual = 0, subStr = 0, subStrChar = 0;
    while (dir[charAtual] != '\0')
    {
        if (dir[charAtual] == '/')
        {
            vetDir[subStr][subStrChar] = '\0';
            subStrChar = 0;
            ++subStr;
            ++charAtual;
            continue;
        }

        vetDir[subStr][subStrChar] = dir[charAtual];
        ++subStrChar;
        ++charAtual;
    }

    Dirs *result = (Dirs *)malloc(sizeof(Dirs));
    if (result == NULL)
        return NULL;

    result->tamStr = tamStr;
    result->qtdDir = qtdBarras + 1;
    result->vetDir = vetDir;

    return result;
}

bool isArquivo(char *nome)
{
    if(nome == NULL)
        return false;
    int i = 0;
    while(nome[i] != '\0')
    {
        if (nome[i] == '.')
            return true;
        ++i;
    }
    return false;
}

Arvore *criaArvore()
{
    Arvore *arvore = (Arvore *)malloc(sizeof(Arvore));
    if (arvore != NULL)
    {
        Node *raiz = criaNode("C:");
        arvore->raiz = raiz;
    }

    return arvore;
}

Node *criaNode(char *nome)
{
    Node *novo = (Node *)malloc(sizeof(Node));
    if (novo == NULL)
        return NULL;

    novo->nome = nome;
    novo->pai = NULL;
    novo->filho = NULL;
    novo->irmao = NULL;
    novo->isArquivo = isArquivo(nome);

    return novo;
}

bool nomeRepetido(Node *pai, char *alvo)
{
    Node *aux = pai->filho;
    while (aux != NULL)
    {
        if (strcmp(alvo, aux->nome) == 0)
            return true;
        aux = aux->irmao;
    }
    return false;
}

bool addNode(Node *pai, char *nome)
{
    if (isArquivo(pai->nome))
        return false;

    Node *novo = criaNode(nome);
    if (novo == NULL)
        return false;

    novo->pai = pai;

    if (pai->filho == NULL)
        pai->filho = novo;
    else
    {
        if (nomeRepetido(pai, nome))
        {
            free(novo);
            return false;
        }
        Node *temp = pai->filho;
        while (temp->irmao != NULL)
            temp = temp->irmao;
        temp->irmao = novo;
    }

    return true;
}

bool remNode(Node *node)
{
    if (node == NULL)
        return false;

    Node *pai = node->pai;
    if(pai != NULL)
    {
        Node *filho = pai->filho;
    
        if (node == filho && filho->irmao == NULL)
        {
            pai->filho = NULL;
            remover(node);
            return true;
        }
        if (node == filho)
        {
            pai->filho = node->irmao;
            remover(node);
            return true;
        }
    
        while (filho->irmao != node)
            filho = filho->irmao;
    
        filho->irmao = node->irmao;
    }
    
    remover(node);
    return true;
}

void remover(Node *node)
{
    if (node == NULL)
        return;

    remover(node->filho);
    if (node->filho != NULL)
        remover(node->filho->irmao);

    free(node);
}

void listar(Node *alvo)
{
    if (isArquivo(alvo->nome))
        return;
        
    if(alvo == NULL)
        return;

    if (alvo->filho == NULL)
        return;

    Node *aux = alvo->filho;
    while (aux != NULL)
    {
        printf("%s      ", (isArquivo(aux->nome) ? "<ARQ>" : "<DIR>"));
        printf("%s\n", aux->nome);

        aux = aux->irmao;
    }
}

void imprimeLoc(Node *alvo)
{
    if (alvo == NULL)
        return;

    imprimeLoc(alvo->pai);
    if (alvo->pai == NULL)
        printf("%s", alvo->nome);
    else
        printf("/%s", alvo->nome);
}

int busca(Node *node, char *nome)
{
    if (node == NULL)
        return 0;

    if (strcmp(node->nome, nome) == 0)
    {
        imprimeLoc(node);
        printf("\n");
        return 1;
    }

    int filho = busca(node->filho, nome);
    int irmao = busca(node->irmao, nome);
    
    return filho | irmao;
}

bool isSubstring(char *str, char *subStr)
{
    int i = 0;
    while (subStr[i] != '\0')
    {
        if (subStr[i] != str[i])
            return false;
        ++i;
    }

    return true;
}

void liberaDir(Dirs *dir)
{
    if(dir != NULL)
    {
        for (int i = 0; i < dir->qtdDir; i++)
            free(dir->vetDir[i]);

        free(dir);
    }
}

Node *encontrarPasta(Node *atual, char *nome)
{
    if (atual->filho == NULL)
        return NULL;

    Node *aux = atual->filho;
    while (aux != NULL)
    {
        if (strcmp(aux->nome, nome) == 0)
            return aux;
        aux = aux->irmao;
    }
    
    if(strcmp(nome, "") == 0 || strcmp(nome, " ") == 0 || strcmp(nome, "\0"))
        return NULL;

    bool parecidoEncontrado = false;
    aux = atual->filho;
    
    printf("Diretório não encontrado. Resultados possíveis:\n");
    
    while (aux != NULL)
    {
        if (isSubstring(aux->nome, nome))
        {
            printf("%s\n", aux->nome);
            parecidoEncontrado = true;
        }
        aux = aux->irmao;
    }

    if (!parecidoEncontrado)
        printf("Diretório não encontrado.\n");

    return NULL;
}

Node *entrarPasta(Node *atual, char *nome)
{
    if (atual == NULL || strcmp(nome, "") == 0)
        return atual;
    
    if(strcmp(nome, ".") == 0 || strcmp(nome, "..") == 0)
    {
        if(atual->pai != NULL)
            return atual->pai;
        
        return atual;
    }

    Node *proxDir = encontrarPasta(atual, nome);
    if (proxDir == NULL)
        return atual;
        
    if(isArquivo(proxDir->nome))
        return atual;

    return proxDir;
}

#ifdef _WIN32
void clear()
{
    system("cls");
}
#endif

#ifdef __linux__
void clear()
{
    system("clear");
}
#endif

bool freeArvore(Arvore *arvore)
{
    if (!remNode(arvore->raiz))
        return false;

    free(arvore);
    arvore = NULL;

    return true;
}

char *nomeFuncao(char *str)
{
    int i = 0;
    char *resultado = (char*)malloc(MAX_LINHA*sizeof(char));
    if(resultado == NULL)
        return NULL;

    while(str[i] != ' ' && str[i] != '\0')
    {
        resultado[i] = str[i];
        i++;
    }

    resultado[i] = '\0';

    return resultado;
}

char *argumentoFuncao(char *str)
{
    int i = 0;

    while (str[i] != ' ' && str[i] != '\0')
        i++;
        
    i++;

    char *resultado = (char*)malloc((strlen(str) - i + 1) * sizeof(char));
    if (resultado == NULL)
        return NULL;

    int j = 0;
    while (str[i] != '\0')
    {
        resultado[j] = str[i];
        i++;
        j++;
    }
    resultado[j] = '\0';

    return resultado;
}

void menuAjuda()
{
    printf("CD            Acessa o diretório especificado.\n");
    printf("SEARCH        Busca um arquivo/pasta e informa sua localização.\n");
    printf("RM            Remove o diretório especificado ou então um arquivo dentro da pasta atual.\n");
    printf("LIST          Lista todos os componentes dentro da pasta atual.\n");
    printf("MKDIR         Cria uma pasta com o nome de seu argumento, dentro da pasta atual.\n");
    printf("RENAME        Troca o nome de um arquivo. Deve estar na pasta atual. Sintaxe: rename \"arq1\" \"arq2\".\n");
    printf("CLEAR         Limpa o conetúdo atual da tela.\n");
    printf("HELP          Exibe este menu atual de ajuda.\n");
    printf("EXIT          Encerra o programa.\n");
}

bool isCaminho(char *str)
{
    int i = 0;
    while(str[i] != '\0')
    {   
        if(str[i] == '/')
            return true;
        i++;
    }
    return false;
}

bool removerCaminho(Arvore *arvore, char *caminho)
{
    if(arvore == NULL)
        return false;

    Dirs* dir = separarDiretorios(caminho);
    if(dir == NULL)
        return false;
    
    Node *atual = arvore->raiz;

    for (int i = 0; i < dir->qtdDir; i++)
        atual = entrarPasta(atual, dir->vetDir[i]);
    
    remNode(atual);
    return true;
}

Node* entrarCaminho(Arvore *arvore, char *caminho)
{
    if(arvore == NULL)
        return NULL;

    Dirs* dir = separarDiretorios(caminho);
    if(dir == NULL)
        return NULL;
    
    Node *atual = arvore->raiz;

    for (int i = 0; i < dir->qtdDir; i++)
    {
        atual = entrarPasta(atual, dir->vetDir[i]);
        if(atual == NULL)
            return NULL;
    }
    return atual;
}

bool renomear(Node *pai, char *arg)
{
    if(pai == NULL)
        return false;
        
    char* antigo = (char*)malloc((strlen(arg)+1)*sizeof(char));
    if(!antigo)
        return false;
        
    char* novo = (char*)malloc((strlen(arg)+1)*sizeof(char));
    if(!novo)
    {
        free(antigo);
        return false;
    }
    
    int f1 = -1, f2 = -1, f3 = -1, f4 = -1, i = 0, j;
    
    while(arg[i] != '\0')
    {
        if(arg[i] == '"' && f1 == -1)
            f1 = i;
        else if(arg[i] == '"' && f2 == -1)
            f2 = i;
        else if(arg[i] == '"' && f3 == -1)
            f3 = i;
        else if(arg[i] == '"' && f4 == -1)
            f4 = i;
        i++;
    }
    
    if(f1 == -1 || f2 == -1 || f3 == -1 || f4 == -1 || f2 == f1 + 1 || f4 == f3 + 1)
    {
        free(antigo);
        free(novo);
        printf("Erro: sintaxe errada do comando.\n");
        return false;
    }
    
    j = 0;
    for(i = f1+1; i < f2; i++)
    {
        antigo[j] = arg[i];
        j++;
    }
    antigo[j] = '\0';
    
    j = 0;
    for(i = f3+1; i < f4; i++)
    {
        novo[j] = arg[i];
        j++;
    }
    novo[j] = '\0';
        
    return trocarNomes(pai, antigo, novo);
}

bool trocarNomes(Node *pai, char *antigo, char *novo)
{
    if(pai == NULL || novo == NULL || antigo == NULL)
        return false;
        
    Node *atual = encontrarPasta(pai, antigo);
    if(!atual)
        return false;    
        
    if(isArquivo(novo) ^ isArquivo(atual->nome))
        return false;
    
    
    atual->nome = novo;
    return true;
}

void exibirParecidos(Arvore *arvore, char *nome)
{
    if(arvore == NULL)
        return;
    
    printf("Diretório não encontrado, possiveis resultados: \n");
    buscaNoStop(arvore->raiz, nome);
    
}

void buscaNoStop(Node *node, char *nome)
{
    if (node == NULL)
        return;

    if (isSubstring(node->nome, nome))
    {
        imprimeLoc(node);
        printf("\n");
    }

    buscaNoStop(node->filho, nome);
    buscaNoStop(node->irmao, nome);
}


void iniciarPrograma()
{
    Arvore *arvore = criaArvore();
    if (arvore == NULL)
        return;

    if (!adicionarTxtArvore(arvore))
        return;

    Node *atual = arvore->raiz;
    char opcao[MAX_LINHA];

    while (1)
    {
        imprimeLoc(atual);
        printf(" >");
        fgets(opcao, MAX_LINHA, stdin);
        opcao[strcspn(opcao, "\n")] = '\0';
        
        char *comando = nomeFuncao(opcao);
        char *argumento = argumentoFuncao(opcao);
            
        
        // printf("[(%s)(%s)]\n", comando, argumento); // testes
        int opc = 0;
        
        if (strcmp(comando, "cd") == 0)
            opc = 1;
        else if (strcmp(comando, "search") == 0)
            opc = 2;
        else if (strcmp(comando, "rm") == 0)
            opc = 3;
        else if (strcmp(comando, "list") == 0)
            opc = 4;
        else if (strcmp(comando, "mkdir") == 0)
            opc = 5;
        else if (strcmp(comando, "rename") == 0)
            opc = 6;
        else if (strcmp(comando, "clear") == 0)
            opc = 7;
        else if (strcmp(comando, "help") == 0)
            opc = 8;
        else if (strcmp(comando, "exit") == 0)
            opc = 9;

        switch(opc)
        {
            case 1:
                if(!isCaminho(argumento))
                {
                    Node *temp = atual;
                    atual = entrarPasta(atual, argumento);
                    if(temp == atual)
                        exibirParecidos(arvore, argumento);
                }
                else
                {
                    Node *temp = atual;
                    atual = entrarCaminho(arvore, argumento);
                    if(atual == NULL);
                    atual = temp;
                    printf("Erro: caminho inválido.\n");
                }

                break;
            case 2:
                if(!busca(arvore->raiz, argumento))
                    printf("\nErro: argumento '%s' não encontrado.\n", argumento);
                break;
            case 3:
                if(!isCaminho(argumento)) 
                {
                    if(!remNode(encontrarPasta(atual, argumento))) 
                    {
                        printf("Erro: argumento inválido.\n");
                    }
                } 
                else
                {
                    if(!removerCaminho(arvore, argumento)) 
                    {
                        printf("Erro: caminho inválido.\n");
                    }
                }
                break;
            case 4:
                listar(atual);
                break;
            case 5:
                addNode(atual, argumento);
                break;
            case 6:
                renomear(atual, argumento);
                break;
            case 7:
                clear();
                break;
            case 8:
                menuAjuda();
                break;
            case 9:
                freeArvore(arvore);
                break;
            default:
                break;
        }

        if(opc == 9)
            break;
        printf("\n");
    }
}

