# EP 11 — Caixas do supermercado

"Um supermercado tem 3 caixas, e cada um tem a sua fila de clientes. Para que nenhuma fila fique muito maior que as outras, todo cliente que chega entra na fila mais curta. Quando um caixa fecha, seus clientes são redistribuídos, um a um, entre os caixas que continuam abertos. Você vai implementar o TAD Queue (uma fila encadeada) e um programa que lê uma sequência de eventos e mostra, passo a passo, o que acontece em cada caixa."

O projeto implementa uma TAD `Queue` sobre lista ligada e um `main` que processa um
arquivo de eventos linha a linha, imprimindo o que acontece a cada passo.


## Estrutura do repositório

| Arquivo | Papel |
| --- | --- |
| `queue.h` | Tipos `QueueNode` / `Queue` e as assinaturas das 5 funções (interface pública) |
| `queue.c` | Structs e implementação de `q_create`, `q_enqueue`, `q_dequeue`, `q_size`, `q_free` |
| `main.c` | Leitura de `events.txt`, máquina de eventos `C`/`A`/`F` e impressão da situação final |
| `Makefile` | Compilação com `gcc -Wall` e execução |
| `events.txt` | Arquivo de eventos de entrada |


Os 5 arquivos ficam na raiz do repositório.


## Formato de entrada e saída

Entrada — uma evento por linha:

| Evento | Formato | Exemplo |
| --- | --- | --- |
| Chegada | `C <senha>` | `C 101` |
| Atendimento | `A` | `A` |
| Fechamento | `F <caixa>` | `F 0` |

Saída — uma linha por ocorrência:

| Ocorrência | Formato |
| --- | --- |
| Cliente alocado ou redistribuído | `Cliente <senha> -> caixa <i>` |
| Atendimento | `Caixa <i> atende <senha>` |
| Fechamento | `Caixa <i> fechado` (antes das linhas de redistribuição) |
| Estado final | `situação final`, depois `Caixa <i>: fechado`, `vazio` ou as senhas na ordem da fila |

Execução:

```console
$ make
gcc -Wall -c main.c -o main.o
gcc -Wall -c queue.c -o queue.o
gcc -Wall -o checkout_ep main.o queue.o
./checkout_ep
Cliente 101 -> caixa 0
Cliente 102 -> caixa 1
Cliente 103 -> caixa 2
Cliente 104 -> caixa 0
Cliente 105 -> caixa 1
Caixa 0 atende 101
Caixa 1 atende 102
Caixa 2 atende 103
Caixa 0 fechado
Cliente 104 -> caixa 2
Cliente 106 -> caixa 1
Caixa 1 atende 105
Caixa 2 atende 104
situação final
Caixa 0: fechado
Caixa 1: 106
Caixa 2: vazio
```

## Decisões de implementação

- **Fila com `first`, `last` e `size`:** guardar a cauda e a quantidade é o que torna
  `q_enqueue` e `q_dequeue` `O(1)` — não é preciso percorrer a lista em nenhuma das duas.
- **Cauda volta a `NULL` ao esvaziar:** sem isso, um `enqueue` posterior escreveria em
  um nó já liberado (`use-after-free`).
- **`menorFilaCurta`:** percorre os caixas em ordem crescente, ignora os fechados e só
  troca o melhor quando encontra `q_size` **menor**. O empate cai naturalmente no menor
  índice, sem uma condição extra.
- **Fechar antes de redistribuir:** ao tratar `F`, a flag `aberto` é desligada antes do
  loop de redistribuição, para que um cliente não seja devolvido ao caixa que fecha.
- **Listar sem quebrar o encapsulamento:** como `main.c` só conhece `queue.h`, a fila
  final é impressa retirando e recolocando cada senha (`q_dequeue` → imprime →
  `q_enqueue`) `q_size` vezes; a ordem é preservada.

### Complexidade

| Operação | Custo |
| --- | --- |
| `q_create`, `q_enqueue`, `q_dequeue`, `q_size` | `O(1)` |
| `q_free` | `O(n)` |
| Cada evento (`C`, `A`, `F`) | `O(3)` = `O(1)` (número fixo de caixas) |
| Memória | `O(n)` por fila, liberada integralmente ao final |
