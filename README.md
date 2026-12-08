# EV Router Planner — Otimização de Rotas para Veículos Elétricos

*Módulo da disciplina*: Dynamic Programming

*Link da Apresentação*: https://drive.google.com/file/d/1LH5KXmi9PEoLlXUj9iUcBKbcpREYlS3R/view?usp=drive_link 

## Alunos
| **Matrícula** | **Aluno** |
| --- | --- |
| 251012313 | Luis Gustavo Ferreira Nunes | 
| 251013624 | Mateus Alves Araujo | 

Simulador interativo desenvolvido em **C++** e **Raylib** para planejamento de rotas de menor gasto energético em redes rodoviárias com relevo variado, aplicando o algoritmo de **Bellman-Ford** (Programação Dinâmica) para lidar com **arestas de peso negativo** provenientes da frenagem regenerativa.

---

## 1. O Problema Real Resolvido

Em sistemas de navegação convencionais para veículos a combustão, o custo de deslocamento entre dois pontos é estritamente positivo (distância ou tempo), permitindo o uso direto do algoritmo de Dijkstra. Contudo, **veículos elétricos (EVs)** possuem sistemas de **frenagem regenerativa** capazes de converter energia potencial gravitacional e cinética em carga elétrica durante descidas íngremes.

Isso transforma o grafo rodoviário em uma rede direcionada com pesos positivos e negativos:
- **Subidas íngremes ($w > 5\text{ kWh}$):** Alto consumo energético da bateria.
- **Trechos planos ($0 \le w \le 5\text{ kWh}$):** Consumo moderado para vencer atrito e resistência aerodinâmica.
- **Descidas regenerativas ($w < 0\text{ kWh}$):** Ganho líquido de energia armazenada na bateria.

### Por que Bellman-Ford em vez de Dijkstra?
O algoritmo de Dijkstra assume que adicionar uma aresta a um caminho nunca reduz o custo acumulado — premissa violada quando existem arestas negativas. O **Bellman-Ford** relaxa sistematicamente todas as arestas do grafo, encontrando o caminho de menor gasto energético líquido e detectando anomalias topológicas como **ciclos negativos** (circuitos fechados onde a soma dos pesos é menor que zero, o que violaria a conservação de energia na física real e geraria ganhos infinitos).

Figura 1: Grafo
<img width="1377" height="837" alt="image" src="https://github.com/user-attachments/assets/711e17dd-f0dd-490b-8432-42c6b70f5dd2" />

---

## 2. Arquitetura do Projeto

O código é modularizado separando o núcleo algorítmico (`core`) da camada de visualização gráfica (`ui`):

```text
G8_Programacao_Dinamica_PA_26.2/
├── CMakeLists.txt                  # Configuração de build e FetchContent do Raylib
├── include/
│   ├── core/
│   │   ├── graph.hpp               # Estruturas Node, Edge, TerrainType e Graph
│   │   └── bellman_ford.hpp        # Assinatura de find_optimal_ev_route e RouteResult
│   └── ui/
│       └── map_renderer.hpp        # Interface de renderização e detecção de clique
├── src/
│   ├── core/
│   │   ├── graph.cpp               # Presets de mapas (Serra e Ciclo Negativo)
│   │   └── bellman_ford.cpp        # Implementação do Bellman-Ford e simulação de bateria
│   ├── ui/
│   │   └── map_renderer.cpp        # Desenho de arestas paralelas, setas, nós e legenda
│   └── main.cpp                    # Loop principal Raylib, eventos de entrada e HUD
└── README.md

```

---

## 3. Análise de Complexidade

Seja $V = |N|$ o número de vértices (cidades/estações) e $E = |A|$ o número de arestas direcionadas (trechos rodoviários).

### Complexidade Temporal: $O(V \cdot E)$

1. **Inicialização ( $O(V)$ ):** Alocação e preenchimento dos vetores de distância (`distances`) com $+\infty$ e predecessores (`parents`) com `-1`, definindo `distances[start_node] = 0`.
2. **Relaxamento de Arestas ( $O(V \cdot E)$ ):** O laço externo executa no máximo $V - 1$ iterações (o comprimento máximo de qualquer caminho simples em um grafo sem ciclos). Em cada iteração, todas as $E$ arestas são percorridas e relaxadas em $O(1)$. Com a otimização de parada antecipada (*early exit* via flag `updated`), o melhor caso ocorre em $\Omega(E)$, enquanto o pior caso é $\Theta(V \cdot E)$.
3. **Detecção de Ciclos Negativos ( $O(E)$ ):** Uma passagem adicional sobre todas as $E$ arestas verifica se alguma distância ainda pode ser reduzida na $V$-ésima iteração.
4. **Reconstrução do Caminho e Histórico de Bateria ( $O(V)$ ):** Percorre os ponteiros `parents` do destino até a origem e simula o nível da bateria respeitando o teto máximo (`max_battery = 50.0 kWh`).

Figura 2: Grafo com Ciclo Negativo
<img width="1377" height="837" alt="image" src="https://github.com/user-attachments/assets/06d2c253-40af-40b8-b956-0ed00a478e37" />

$$\text{Tempo Total} = O(V) + O(V \cdot E) + O(E) + O(V) = O(V \cdot E)$$

### Complexidade Espacial: $O(V + E)$

- O armazenamento do grafo em listas de vértices e arestas ocupa $O(V + E)$.
- Os vetores auxiliares do algoritmo (`distances`, `parents`, `path` e `battery_history`) requerem $O(V)$ de memória adicional.

---

## 4. Instruções de Compilação e Execução

### Pré-requisitos

- Compilador C++ com suporte a **C++17** ou superior (GCC/Clang)
- **CMake** ($\ge 3.16$)
- Bibliotecas de desenvolvimento **X11** e **OpenGL** (necessárias para o Raylib/GLFW no Linux)

#### Instalação de dependências no Fedora:

```bash
sudo dnf install cmake gcc-c++ libX11-devel libXcursor-devel libXi-devel libXinerama-devel libXrandr-devel mesa-libGL-devel

```

#### Instalação de dependências no Ubuntu/Debian:

```bash
sudo apt update && sudo apt install cmake g++ libx11-dev libxcursor-dev libxi-dev libxinerama-dev libxrandr-dev libgl1-mesa-dev

```

### Compilando e Executando

O CMake baixa e compila o **Raylib** automaticamente na primeira configuração:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
./build/ev_route_bellman_ford

```

---

## 5. Controles e Legenda Visual

A aplicação abre uma janela interativa de **1280x720** a **60 FPS** com recálculo automático da rota sempre que a origem, o destino ou o cenário são modificados:

| Ação / Tecla | Função |
| --- | --- |
| **Clique Esquerdo** sobre um nó | Define o vértice como **Origem** (destacado em **Ciano**) |
| **Clique Direito** sobre um nó | Define o vértice como **Destino** (destacado em **Dourado**) |
| **Tecla `1`**| Carrega o **Mapa da Serra** (grafo válido com trechos regenerativos) |
| **Tecla `2`** | Carrega o **Mapa com Ciclo Negativo** (testa o bloqueio topológico) |
| **`ESC`** | Encerra a aplicação |

### Código de Cores no Mapa

- **Linha Dourada:** Rota ótima de menor gasto energético calculada pelo Bellman-Ford.
- **Verde Esmeralda (`< 0 kWh`):** Descida regenerativa (recupera carga para a bateria).
- **Cinza Ardósia (`0 a 5 kWh`):** Trecho plano de baixo consumo.
- **Vermelho Coral (`> 5 kWh`):** Subida íngreme de alto consumo energético.
