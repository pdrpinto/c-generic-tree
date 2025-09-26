#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

typedef struct dirs
{
    int tamStr;
    int qtdDir;
    char **vetDir;
} Dirs;

typedef struct node
{
    char *nome;
    bool isArquivo;
    struct node *pai;
    struct node *filho;
    struct node *irmao;
} Node;

typedef struct arvore
{
    Node *raiz;
} Arvore;

bool adicionarTxtArvore(Arvore *arvore);
Dirs *obterDiretorio(FILE *arquivo);
bool addDirArvore(Arvore *arvore, Dirs *diretorio);
Dirs *separarDiretorios(char *local);
bool isArquivo(char *nome);
Arvore *criaArvore();
Node *criaNode(char *nome);
bool nomeRepetido(Node *pai, char *alvo);
bool addNode(Node *pai, char *nome);
bool remNode(Node *alvo);
void remover(Node *node);
void listar(Node *alvo);
void imprimeLoc(Node *alvo);
int busca(Node *arvore, char *nome);
bool isSubstring(char *str, char *subStr);
void liberaDir(Dirs *dir);
Node *encontrarPasta(Node *atual, char *nome);
Node *entrarPasta(Node *atual, char *nome);
void clear();
bool freeArvore(Arvore *arvore);
char *nomeFuncao(char *str);
char *argumentoFuncao(char *str);
void menuAjuda();
bool isCaminho(char *str);
bool removerCaminho(Arvore *arvore, char *caminho);
Node* entrarCaminho(Arvore *arvore, char *caminho);
bool renomear(Node *pai, char *arg);
bool trocarNomes(Node *pai, char *antigo, char *novo);
void exibirParecidos(Arvore *arvore, char *nome);
void buscaNoStop(Node *node, char *nome);
void iniciarPrograma();
