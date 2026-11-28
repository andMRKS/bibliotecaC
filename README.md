# Sistema de Gerenciamento de Biblioteca em Linguagem C

Projeto desenvolvido para a atividade **MAPA** da disciplina **Linguagem e Técnicas de Programação** (Curso de Análise e Desenvolvimento de Sistemas — **UniCesumar**).

## Funcionalidades

- **Gerenciamento de Livros:** cadastro sem códigos duplicados, listagem completa, pesquisa por código, título ou autor e busca avançada com múltiplos filtros.
- **Gerenciamento de Usuários:** cadastro sem matrículas duplicadas, listagem e busca por matrícula ou nome.
- **Gerenciamento de Empréstimos:** realização de empréstimos com cálculo automático de devolução em 7 dias, controle automático de exemplares disponíveis e status (`Disponivel` / `Emprestado`), devolução mantendo histórico, renovação (+7 dias) e consulta de empréstimos em atraso.
- **Relatórios:** ranking de livros mais emprestados, relatório de usuários com atraso e histórico geral de empréstimos.
- **Persistência e Backup Automático:** gravação automática em `livros.txt`, `usuarios.txt` e `emprestimos.txt`, criando cópias de segurança (`*_backup.txt`) antes de cada sobrescrita.

## Como Compilar e Executar

### No Dev-C++ (Windows)
1. Abra o arquivo `biblioteca.c` no Dev-C++.
2. Pressione **F11** (*Compilar e Executar*).

### Via Terminal (GCC / ANSI C89)
```bash
gcc -std=c89 -pedantic -Wall -Wextra biblioteca.c -o biblioteca
./biblioteca
```

## Estrutura do Repositório

- `biblioteca.c`: código-fonte completo do sistema.
- `README.md`: documentação do projeto.
- `.gitignore`: ignora executáveis compilados e arquivos temporários.
