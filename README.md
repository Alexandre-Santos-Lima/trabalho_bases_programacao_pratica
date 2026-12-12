# Sistema de Cadastro de Aluno e Notas

Programa em linguagem C, executado em modo console, desenvolvido como trabalho avaliativo da disciplina
**Bases de Programação** do curso de Engenharia de Computação da Universidade Veiga de Almeida (UVA).

## Problema resolvido

O programa organiza o registro do desempenho de um aluno. Por meio de um menu, o usuário:

1. **Cadastra o aluno**: nome completo e data de nascimento;
2. **Cadastra as notas** de três provas;
3. **Vê o resultado**: a nota de cada prova, a maior e a menor nota, a média e a situação final
   (**Aprovado(a)** com média igual ou superior a 6,0, ou **Reprovado(a)**).

Todas as entradas são validadas e o programa pede uma nova leitura até receber um valor válido:

- opção do menu inexistente ou que não seja um número;
- nome vazio, com números ou longo demais;
- data em formato errado, inexistente (considera anos bissextos) ou fora do intervalo de 1900 a 2026;
- nota que não seja um número ou que esteja fora da faixa de 0 a 10.

O programa também impede cadastrar notas antes do aluno e ver o resultado antes das notas.

## Como compilar e executar

**Jeito mais fácil:** abra o arquivo `main.c` em um compilador on-line (OnlineGDB ou Programiz) ou em uma IDE
(Code::Blocks, Dev-C++ ou VS Code) e clique em **Run** / **Executar**.

**Pelo terminal:** dentro da pasta do projeto, compile e depois execute:

```bash
gcc main.c -o main
./main
```

No Windows, o segundo comando é só `main`.

## Exemplo de uso

Opção 3 escolhida depois de cadastrar o aluno (opção 1) e as notas 7.5, 5 e 9 (opção 2):

```
========== MENU ==========
1 - Cadastrar aluno
2 - Cadastrar notas
3 - Ver resultado
0 - Sair
Escolha uma opcao: 3

========= RESULTADO =========
Aluno: Maria Silva
Nascimento: 29/02/2024
Prova 1:  7.50
Prova 2:  5.00
Prova 3:  9.00
Maior nota:  9.00
Menor nota:  5.00
Media:       7.17
Situacao:   Aprovado(a)
```

> As notas devem ser digitadas com **ponto** como separador decimal (ex.: `7.5`).

## Integrantes

| Nome completo | Matrícula |
|---|---|
| Alexandre Santos Lima | 1260206937 |
| Daniel Messias Pereira | 1260201012 |
| João Lucas Oliveira Pinheiro | 1260203754 |
| Lucas de Souza Melo Almeida | 1260108921 |
| Matheus Melo Rosas | 1260206617 |
