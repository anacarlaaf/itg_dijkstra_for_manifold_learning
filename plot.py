import pandas as pd
import matplotlib.pyplot as plt

# Lê o CSV sem cabeçalho
df = pd.read_csv("resultados.csv", header=None)

# Nomeando colunas para facilitar
df.columns = ["tam_input", "Heap Binário", "Dial", "2-Level Bucket Heap"]

# Plotando
plt.figure(figsize=(10, 6))
plt.plot(df["tam_input"], df["Heap Binário"], marker="o", label="Heap Binário")
plt.plot(df["tam_input"], df["Dial"], marker="o", label="Dial")
plt.plot(df["tam_input"], df["2-Level Bucket Heap"], marker="o", label="2-Level Bucket Heap")

plt.xlabel("Tamanho da entrada")
plt.ylabel("Tempo (ms)")
plt.title("Filas de Prioridade aplicadas ao Dijkstra em um grafo esparso que modela um swiss roll")
plt.legend()
plt.grid(True)
plt.xscale("log")   # opcional, útil para entradas grandes
plt.tight_layout()
plt.show()
