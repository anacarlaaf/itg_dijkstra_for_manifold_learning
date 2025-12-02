#include "priority_queues.cpp"
#include <iostream>
using namespace std;

//g++ -std=c++20 main.cpp -o main

using ll = long long;
using par = pair<ll,int>;
using graph_t = vector<vector<par>>;
using pq_t = priority_queue_inter*;

const ll oo = 1e17;

enum PQType {
    BINARY_HEAP,
    MY_BINARY_HEAP,
    DIAL,
    TWO_LEVEL_BUCKET,
};

pq_t create_pq(PQType type, ll c) {
    switch(type) {
        case BINARY_HEAP: return new heap_binario();
        case DIAL: return new dial(c);
        case TWO_LEVEL_BUCKET: return new _2_lv_bkt(c);
        default: return nullptr;
    }
}

string pq_type_to_string(PQType type) {
    switch(type) {
        case BINARY_HEAP: return "BINARY_HEAP";
        case DIAL: return "DIAL";
        case TWO_LEVEL_BUCKET: return "TWO_LEVEL_BUCKET";
        default: return "UNKNOWN";
    }
}

struct timer {
    chrono::high_resolution_clock::time_point begin, end;
    timer() {
        start();
    }
    void start() {
        begin = chrono::high_resolution_clock::now();
    }
    void stop() {
        end = chrono::high_resolution_clock::now();
    }
    int elapsed() {
        return chrono::duration_cast<chrono::milliseconds>(end - begin).count();
    }
};

struct dijsktra {
    int t = 0;
    graph_t adj;
    int n, s;
    ll c;
    
    pq_t q;
    vector<ll> d, p;

    void init_dijkstra(auto &d, auto &p, pq_t &q, const int n, const int s) {
        d = vector<ll>(n, oo);
        p = vector<ll>(n, -1);
        d[s] = 0;
        if (q) {
            q->clear();
        }
        ll o = 0;
        q->insert(s, 0, &o);
    }

    void dijkstra(const auto &adj, auto &d, auto &p, pq_t &q) {
        while(!q->empty()) {
            auto [du, u] = q->extract_min();
            if(d[u] < du) continue;

            for(auto [w, v] : adj[u]) {
                if(d[v] > d[u] + w) {
                    p[v] = u;
                    d[v] = d[u] + w;
                    q->insert(v, d[v], &w);
                }
            }
        }
    };
};

int main() {
    printf("Começando...\n");
    
    dijsktra dij_r;
    timer otimer;
    PQType pqs[3] = {BINARY_HEAP, DIAL, TWO_LEVEL_BUCKET};

    string filename = "grafo.txt";
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Erro ao abrir o arquivo: " << filename << endl;
        return 1;
    }

    string line;

    // Lê n e m da primeira linha
    getline(file, line);
    istringstream iss(line);
    int n, m;
    iss >> n >> m;
    
    dij_r.n = n;
    dij_r.adj.resize(n + 1); // +1 porque os vértices começam em 1

    printf("n = %d, m = %d\n", n, m);

    int edge_count = 0;
    while (getline(file, line)) {
        istringstream iss(line);
        int a, b;
        double c;
        ll c_int;
        
        if (iss >> a >> b >> c) {
            c_int = static_cast<ll>(c * 1000); // converte para inteiro
            dij_r.adj[a].push_back({c_int, b});
            dij_r.adj[b].push_back({c_int, a});
            edge_count++;
        }
    }
    file.close();

    printf("Grafo lido: %d arestas processadas\n", edge_count);

    ll max_cost = 0;
    for (int i = 1; i <= n; i++) {
        for (auto [w, v] : dij_r.adj[i]) {
            max_cost = max(max_cost, w);
        }
    }
    dij_r.c = max_cost;
    cout << "Maior peso: " << max_cost << "\n";

    int elap_sum = 0;
    for(PQType pq : pqs) {
        dij_r.q = create_pq(pq, dij_r.c);
        if(!dij_r.q) continue;
        
        elap_sum = 0;
        for(int i = 0; i < 10; i++) {
            otimer.start();
            dij_r.init_dijkstra(dij_r.d, dij_r.p, dij_r.q, dij_r.n + 1, 1); // +1 para índices 1-based
            dij_r.dijkstra(dij_r.adj, dij_r.d, dij_r.p, dij_r.q);
            otimer.stop();

            elap_sum += otimer.elapsed();
        }
        float elap_avg = elap_sum / 10.00;
        printf("%s - tempo medio de execucao: %f ms\n", pq_type_to_string(pq).c_str(), elap_avg);
        
        delete dij_r.q;
    }
    
    return 0;
}