# Algoritmo-Campello-e-Maculan-1994

O código em C++ implementa o algoritmo de **Coloração de Vértices** de **Campello e Maculan (1994)**. Este algoritmo é um método guloso (heurístico) que tenta colorir os vértices de um grafo usando o menor número de cores possível, garantindo que vértices adjacentes (conectados por uma aresta) nunca tenham a mesma cor.

O código foi estruturado de forma **genérica** usando *templates* e **sobrecarga de funções** para funcionar com as quatro diferentes representações de grafos que foram fornecidas: Lista de Adjacência (ponderada e não-ponderada) e Matriz de Adjacência (ponderada e não-ponderada).

## 🏗️ Estrutura e Funcionalidade

O código é dividido em cinco partes principais, todas usando sobrecarga (`isViable`, `leituraGrafo`, `escritaGrafo`) ou *templates* (`coloracaoCampelloMaculan`) para se adaptar ao tipo de grafo fornecido (`Lista`, `LP`, `Matriz`, ou `MP`):

### 1. Definições de Tipos (`typedef`)
Define os quatro tipos de estruturas de grafo. Por exemplo:
* **`Lista`**: `vector<vector<int>>` para grafos **não-ponderados** (adjacência).
* **`MP`**: `vector<vector<double>>` para Matriz de Adjacência **ponderada**.

### 2. Funções de Leitura e Escrita (`leituraGrafo` e `escritaGrafo`)
Essas funções são sobrecarregadas para ler e exibir os dados de entrada corretamente para cada uma das quatro estruturas (`Lista`, `LP`, `Matriz`, `MP`). Elas garantem que a aresta ou o peso seja armazenado no formato correto da estrutura.

### 3. Função de Viabilidade (`isViable`)
Esta é a função crítica do algoritmo. Ela é sobrecarregada para cada tipo de grafo e implementa a condição central do algoritmo guloso:
* Verifica se o **vértice atual** (`j`) pode ser adicionado à **classe/cor** candidata (`C_k`).
* Um vértice é **viável** se não for adjacente a **nenhum** vértice que já esteja na cor `C_k`. A forma de checar a adjacência muda dependendo se o grafo é uma lista, uma matriz, se tem peso ou não.

### 4. Algoritmo de Coloração (`coloracaoCampelloMaculan`)
Esta função é a implementação direta do pseudocódigo fornecido, utilizando um *template* (`<typename GType>`) para aceitar qualquer uma das quatro estruturas de grafo.
1.  Começa a primeira classe/cor $C_1$ com o primeiro vértice (0).
2.  Itera pelos vértices restantes ($j=1$ a $n-1$).
3.  Para cada vértice $j$, busca a **primeira classe/cor viável** $C_k$ usando a função `isViable`.
4.  Adiciona o vértice $j$ à classe $C_k$ encontrada.
5.  O resultado final é uma lista das classes (cores) utilizadas.

### 5. Função Principal (`main`)
A função principal lida com a entrada de dados (`n` e `m`). Ela deve ser **configurada** para inicializar e chamar as funções com o **tipo de grafo desejado** (no exemplo fornecido, ela está configurada para usar a estrutura `Lista`). Em seguida, chama `coloracaoCampelloMaculan` e imprime o resultado da coloração e o número de cores utilizadas.
