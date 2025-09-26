# Simulador de Sistema de Arquivos em Árvore (C)

Projeto de 2024 que, a partir de um arquivo .txt contendo uma lista de diretórios/arquivos, constrói em memória uma árvore genérica para simular um sistema de arquivos. Depois de carregada a estrutura, é possível navegar, listar, buscar e manipular nós com comandos interativos.

## Recursos principais

- Leitura de uma lista de caminhos e construção de uma árvore genérica em memória
- Navegação pelo “filesystem” simulado (cd, list)
- Busca por nós (search)
- Manipulação da estrutura (mkdir, rename, rm)
- Utilitários (clear, help, exit)

## Estrutura do projeto

- `main.c` — ponto de entrada do programa e loop de comandos
- `arvore.c` — implementação das operações sobre a árvore
- `arvore.h` — cabeçalho da árvore (tipos e assinaturas)
- `in.txt` — exemplo de entrada com lista de caminhos (ajuste conforme sua necessidade)

## Pré‑requisitos

- Compilador C (C11 recomendado)
  - Windows: MinGW‑w64 (gcc) ou LLVM (clang)
  - Linux/macOS: gcc ou clang

## Como compilar (Windows PowerShell)

Usando gcc (MinGW‑w64):

```powershell
gcc -std=c11 -O2 -Wall -Wextra -o simulador.exe main.c arvore.c
```

Ou usando clang:

```powershell
clang -std=c11 -O2 -Wall -Wextra -o simulador.exe main.c arvore.c
```

Isso gera `simulador.exe` na pasta do projeto.

## Como executar

Dependendo de como o programa foi implementado, ele pode:

- Ler o caminho do arquivo de entrada (`in.txt`) via argumento de linha de comando; ou
- Ler a lista da entrada padrão (stdin).

Tente primeiro passar o arquivo como argumento:

```powershell
./simulador.exe in.txt
```

Se a leitura for via stdin, utilize redirecionamento/pipeline:

```powershell
Get-Content .\in.txt | ./simulador.exe
```

Após carregar a árvore, você terá um prompt interativo para digitar comandos.

## Formato do arquivo de entrada (`in.txt`)

- Um caminho por linha, usando separador de diretórios (`/`). Exemplos:

```
home/usuario/documentos
home/usuario/imagens/viagem
home/usuario/imagens/viagem/foto1.jpg
projetos/projeto-a/src
projetos/projeto-b/README.md
```

Observações:
- Caminhos intermediários inexistentes serão criados automaticamente na árvore.
- Ajuste o separador de diretório de acordo com o que foi adotado na implementação.

## Comandos disponíveis

- `help` — mostra ajuda geral ou `help <comando>` para detalhes de um comando específico
- `list` — lista o conteúdo do diretório atual
- `cd <caminho>` — muda o diretório atual (aceita relativo ou absoluto)
- `search <termo>` — busca nós pelo nome (a partir do diretório atual ou global, conforme implementação)
- `mkdir <nome>` — cria um novo diretório como filho do diretório atual
- `rename <antigo> <novo>` — renomeia um nó
- `rm <nome|caminho>` — remove um nó (diretório ou arquivo) e sua subárvore, se houver
- `clear` — limpa a tela do console
- `exit` — encerra o programa

## Exemplos rápidos

- Listar conteúdo atual: `list`
- Navegar para um subdiretório: `cd projetos`
- Voltar ao diretório anterior (se implementado como `cd ..`): `cd ..`
- Criar um diretório: `mkdir src`
- Buscar por um nome: `search foto1`
- Renomear um nó: `rename src source`
- Remover um nó: `rm source`
- Ajuda detalhada: `help rename`

## Licença

Uso acadêmico/educacional. Ajuste conforme necessário para o seu contexto.

---
Se desejar, contribua abrindo uma issue com dúvidas ou sugestões de melhoria do README.