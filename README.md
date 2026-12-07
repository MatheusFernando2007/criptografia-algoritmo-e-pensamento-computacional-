# Atividade 2 – Criptografia Simples (Cifra de César + Sequência Numérica)

**Disciplina:** Algoritmo e Pensamento Computacional – UNICID
**Linguagem:** C

## Identificação

Trabalho feito individualmente (grupo de um integrante só):

| Nome | RGM |
|------|-----|
| Matheus Fernando Garcia de Oliveira | 46864075 |

**Repositório no GitHub:** https://github.com/MatheusFernando2007/criptografia-algoritmo-e-pensamento-computacional-
---

## 1. O que o programa faz

O programa pega uma palavra e "embaralha" ela em duas camadas:

1. **Camada 1 – Cifra de César:** todas as letras andam o mesmo número de posições no alfabeto (o SHIFT).
2. **Camada 2 – Sequência numérica:** cada letra anda um tanto diferente. O deslocamento da letra `i` é `SHIFT + sequência[i]`. Usei a sequência de **Fibonacci** (1, 1, 2, 3, 5, 8, 13, ...).

No final o resultado e os parâmetros são gravados no arquivo `resultado_criptografia.txt`.

## 2. Como usar (passo a passo)

1. Coloque `criptografia.c` em uma pasta (por exemplo `C:\criptografia`).
2. Abra o **Prompt de Comando** e entre na pasta: `cd C:\criptografia`
3. Compile com: `gcc criptografia.c -o criptografia`
   Se der certo, não aparece nada e surge o arquivo `criptografia.exe` na pasta.
4. Execute com: `criptografia`
   Aparece o título e o pedido da palavra.
5. Digite a palavra e aperte Enter.
6. Digite o SHIFT (1 a 25) e aperte Enter.
   Aparecem a camada 1, a camada 2 e a tabela passo a passo.
7. Responda `s` para codificar outra palavra ou `n` para sair.
8. Abra o arquivo `resultado_criptografia.txt` na mesma pasta para ver o log.

Obs.: se o `gcc` não for reconhecido, dá para compilar pelo Dev-C++ ou pelo Code::Blocks, abrindo o arquivo `criptografia.c` e clicando em compilar e executar.

## 3. Regras de entrada (validação)

- **Palavra:** de 1 a 15 letras, só A–Z (sem acento, espaço, número ou símbolo). Maiúsculas e minúsculas são aceitas, o programa converte tudo para minúscula.
- **SHIFT:** número inteiro de 1 a 25.
- Se algo estiver errado, o programa mostra a mensagem de erro e pede de novo.

## 4. Lógica das duas camadas

Para fazer a volta no alfabeto, cada letra vira um número (a = 0, b = 1, ..., z = 25), soma-se o deslocamento e usa-se o resto da divisão por 26 (`% 26`). Assim, depois do `z` volta para o `a`.

**Camada 1 – César**

```
nova_posicao = (posicao + SHIFT) % 26
```

**Camada 2 – Sequência**

```
nova_posicao = (posicao + SHIFT + fibonacci[i]) % 26
```

A função `gerarFibonacci()` preenche um vetor com os 15 primeiros números da sequência (o tamanho máximo da palavra). Como a sequência cresce, o `% 26` garante que o resultado nunca passa do alfabeto.

### Funções do código

| Função | O que faz |
|--------|-----------|
| `lerLinha` | lê o que a pessoa digitou e tira o Enter do final |
| `lerPalavra` | lê e valida a palavra, e converte para minúscula |
| `lerShift` | lê e valida o SHIFT |
| `gerarFibonacci` | monta o vetor com a sequência |
| `cifraCesar` | camada 1 |
| `cifraComSequencia` | camada 2 |
| `mostrarPassoAPasso` | mostra a conta de cada letra na tela |
| `gravarLog` | grava o resultado no arquivo |

## 5. Exemplo de execução

Palavra `coracao` com SHIFT `3`:

```
Palavra original (normalizada): coracao
Camada 1 (Cesar, SHIFT 3): frudfdr
Camada 2 (Cesar + Fibonacci): gswgkle

Letra | Fibonacci | Deslocamento (SHIFT + Fib) | Resultado
------+-----------+----------------------------+----------
  c   |       1   |               4            |    g
  o   |       1   |               4            |    s
  r   |       2   |               5            |    w
  a   |       3   |               6            |    g
  c   |       5   |               8            |    k
  a   |       8   |              11            |    l
  o   |      13   |              16            |    e
```

A última letra mostra a volta no alfabeto: `o` (posição 14) + 16 = 30, e 30 % 26 = 4, que é a letra `e`.

Outro teste, com maiúsculas misturadas (`XyZ`, SHIFT 25): camada 1 = `wxy` e camada 2 = `xya`.

### Observação sobre o exemplo do enunciado

O programa segue a fórmula `SHIFT + sequência[i]`. Com `coracao` e SHIFT 3 a conta acima dá `gswgkle`. O resultado mostrado no exemplo do enunciado parece não bater exatamente com essa fórmula, então preferi seguir a fórmula escrita e deixar a conta passo a passo na tela, para dar para conferir cada letra.

## 6. Arquivo de log

Cada execução acrescenta um bloco no final de `resultado_criptografia.txt` (o arquivo é aberto em modo `"a"`, então não apaga as execuções anteriores):

```
===== Execucao em 07/12/2026 00:22:40 =====
Palavra codificada: gswgkle
SHIFT: 3
Sequencia: Fibonacci
Quantidade de letras: 7
```

## 7. Análise e comparação das sequências

Usando a mesma palavra (`coracao`) e o mesmo SHIFT (3), o resultado muda conforme a sequência. Os valores abaixo foram calculados com a mesma fórmula do programa:

| Método | Sequência usada | Resultado |
|--------|-----------------|-----------|
| Só César (camada 1) | 0, 0, 0, ... | `frudfdr` |
| César + Fibonacci (o que o programa faz) | 1, 1, 2, 3, 5, 8, 13 | `gswgkle` |
| César + PA (começa em 1, razão 2) | 1, 3, 5, 7, 9, 11, 13 | `guzkooe` |
| César + PG (começa em 1, razão 2) | 1, 2, 4, 8, 16, 32, 64 | `gtylvjd` |

(PA e PG aparecem aqui só como comparação teórica. O programa implementa apenas Fibonacci.)

**O que dá para observar:**

- **Só César** é fraca. Existem só 25 chaves possíveis, então qualquer pessoa testa todas em segundos (força bruta). Além disso, letras repetidas viram sempre a mesma letra (no exemplo, os dois `c` e os dois `o` ficam iguais, `f` e `r`).
- **Com a sequência**, a mesma letra pode virar letras diferentes dependendo da posição. No exemplo, o `c` virou `g` na posição 0 e `k` na posição 4, e o `o` virou `s` e `e`. Isso atrapalha a análise de frequência de letras.
- **PA** cresce de forma bem regular, então o padrão é mais fácil de perceber.
- **PG** cresce muito rápido, mas depois do `% 26` os valores começam a se repetir em ciclos, e a letra fica previsível também.
- **Fibonacci** é um meio-termo: cresce de forma menos óbvia que a PA, mas como o resto por 26 se repete a cada 84 termos, para palavras curtas (até 15 letras) isso nem aparece.

**Conclusão:** a camada 2 deixa a cifra mais forte do que o César puro, mas ainda não é segura de verdade. A sequência é conhecida e fixa, então quem descobrir que foi usado Fibonacci só precisa testar os 25 valores possíveis de SHIFT. Uma versão mais forte teria uma sequência secreta ou que dependa de uma chave maior. Para a atividade (e para estudar o conceito), o resultado cumpre o objetivo de mostrar como camadas aumentam a dificuldade de quebrar a cifra.

## 8. Arquivos do projeto

- `criptografia.c` – código-fonte
- `README.md` – esta documentação
- `resultado_criptografia.txt` – log gerado pelo programa quando ele é executado
