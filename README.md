# Atividade 1 — Estruturas de Dados II

**Disciplina:** Estruturas de Dados II

**Linguagem:** C++

**Referência:** Goodrich, Tamassia & Goldwasser — *Data Structures and Algorithms in Python*

---

## Compilação e Execução

```bash
g++ -std=c++17 -o linkedbinarytree linkedbinarytree.cpp
./linkedbinarytree
```

---

## Exercício 1 — LinkedBinaryTree

Implementação da classe de árvores binárias `LinkedBinaryTree` usando estrutura encadeada (linked structure).

**Estrutura do nó:**
- `element` — conteúdo armazenado
- `parent` — referência ao nó pai
- `left` — referência ao filho esquerdo
- `right` — referência ao filho direito

**Operações implementadas:**
| Método | Descrição | Complexidade |
|---|---|---|
| `addRoot(e)` | Cria raiz em árvore vazia | O(1) |
| `addLeft(p, e)` | Adiciona filho esquerdo na posição p | O(1) |
| `addRight(p, e)` | Adiciona filho direito na posição p | O(1) |
| `replace(p, e)` | Substitui elemento na posição p | O(1) |
| `del(p)` | Remove nó na posição p | O(1) |
| `attach(p, T1, T2)` | Anexa T1 e T2 como subárvores de uma folha p | O(1) |
| `root()`, `parent(p)`, `left(p)`, `right(p)` | Acessores de navegação | O(1) |
| `size()`, `isEmpty()`, `isLeaf(p)`, `isRoot(p)` | Consultas | O(1) |

### Resultado da Execução

![Exercício 1](imagens/ex1.png)

---

## Exercício 2 — Traversals: Preorder, Inorder e Postorder (Seção 8.4.4)

Implementação dos três percursos clássicos para a classe `LinkedBinaryTree`, além do percurso em largura (breadth-first).

| Percurso | Ordem de Visita | Resultado do Exemplo |
|---|---|---|
| **Preorder** | Nó → Esquerda → Direita | 1 2 4 5 3 6 |
| **Inorder** | Esquerda → Nó → Direita | 4 2 5 1 6 3 |
| **Postorder** | Esquerda → Direita → Nó | 4 5 2 6 3 1 |
| **Breadth-first** | Nível a nível | 1 2 3 4 5 6 |

### Resultado da Execução

![Exercício 2](imagens/ex1.png)

---

## Exercício 3 — TreeMap: Árvore Binária de Busca

Implementação da classe `TreeMap` que realiza um mapa ordenado usando BST (Binary Search Tree).

**Operações implementadas:**
| Método | Descrição |
|---|---|
| `set(k, v)` | Insere ou atualiza par (chave, valor) |
| `get(k)` | Retorna valor associado à chave k |
| `del(k)` | Remove item com chave k |
| `findMin()` | Retorna par com menor chave |
| `findGe(k)` | Retorna par com menor chave ≥ k |
| `findRange(start, stop)` | Retorna todos os pares com chave em [start, stop) |
| `first()`, `last()` | Menor e maior posição |
| `before(p)`, `after(p)` | Predecessor e sucessor inorder |
| `printTree()` | Imprime estrutura visual da árvore |

### Resultado da Execução

![Exercício 3](imagens/ex2.png)

---

## Exercício 4 — Inserções na BST

Demonstração da BST resultante após inserir as chaves na seguinte ordem:

> **(18, 90, 27, 67, 52, 11, 31, 41, 81, 18, 44, 49, 14, 21, 91, 33, 67, 12, 16, 74, 76, 17, 12, 8, 64)**

**Observação:** Chaves duplicadas (18, 67, 12) apenas atualizam o valor existente, não criam novos nós.

**Árvore resultante (inorder):** 8 11 12 14 16 17 18 21 27 31 33 41 44 49 52 64 67 74 76 81 90 91

### Resultado da Execução

![Exercício 4](imagens/ex3.png)

---

## Exercício 5 — Árvore Binária de Busca Ótima

Implementação do algoritmo de **programação dinâmica** para construção da Árvore Binária de Busca Ótima (Optimal BST).

**Objetivo:** Dadas *n* chaves ordenadas com frequências de acesso, encontrar a BST que minimiza o custo total de busca.

**Algoritmo:**
1. Preenche tabela `cost[i][j]` com o custo mínimo da subárvore ótima para chaves `i..j`
2. Preenche tabela `raiz[i][j]` com o índice da raiz ótima de cada subárvore
3. Reconstrói a árvore a partir da tabela de raízes

**Complexidade:** O(n³) em tempo, O(n²) em espaço.

**Exemplo utilizado:**

| Chave | 10 | 20 | 30 | 40 | 50 |
|---|---|---|---|---|---|
| Frequência | 4 | 2 | 6 | 3 | 1 |

### Resultado da Execução

![Exercício 5](imagens/ex4.png)

---

## Exercício 6 — Árvore Binária de Partilha Ótima

Implementação do algoritmo de **Árvore de Partilha Ótima** (Optimal Partition Tree / Weight-Balanced BST).

**Objetivo:** Dado um conjunto de chaves ordenadas com pesos, construir uma árvore onde cada raiz de subárvore é escolhida para minimizar a diferença de peso entre as subárvores esquerda e direita.

**Algoritmo (guloso-recursivo):**
1. Para cada subintervalo, calcula a soma total dos pesos
2. Escolhe como raiz a chave que minimiza `|soma_esquerda - soma_direita|`
3. Aplica recursivamente para as subárvores esquerda e direita

**Exemplo utilizado:**

| Chave | 10 | 20 | 30 | 40 | 50 |
|---|---|---|---|---|---|
| Peso | 4 | 2 | 6 | 3 | 1 |

### Resultado da Execução

![Exercício 6](imagens/ex5.png)
