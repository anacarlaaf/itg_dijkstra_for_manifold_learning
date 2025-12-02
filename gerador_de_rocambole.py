import numpy as np
from sklearn.datasets import make_swiss_roll
from sklearn.neighbors import kneighbors_graph

# Parâmetros
n_samples = 2000000
k = 10  # número de vizinhos para o grafo

# Gerar dados
X, color = make_swiss_roll(n_samples=n_samples, noise=0.1)

# Construir grafo de vizinhança (matriz esparsa)
graph = kneighbors_graph(X, n_neighbors=k, mode='distance', include_self=False)

# Converter para COO para facilitar leitura
graph = graph.tocoo()

# Abrir arquivo e escrever
with open("grafo.txt", "w") as f:
    n = n_samples
    m = len(graph.data)  # número de arestas (cada linha da matriz)

    f.write(f"{n} {m}\n")

    # Para cada aresta, escrever "a b c"
    # Importante: índices baseados em 0 → se quiser baseados em 1, basta somar +1
    for a, b, c in zip(graph.row, graph.col, graph.data):
        f.write(f"{a} {b} {c:.6f}\n")

print("Arquivo 'grafo.txt' gerado com sucesso!")
