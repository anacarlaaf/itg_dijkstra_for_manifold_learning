#include <vector>
#include <queue>
#include <set>
#include <chrono>
#include <fstream>
#include <sstream>
#include <string>
#include <cmath>
#include <list>
#include <assert.h>
#include <cstring>
using namespace std;
using ll = long long;
using par = pair<ll,int>;

struct priority_queue_inter {
    virtual void insert(int u, ll du, ll *w) = 0;
    virtual par extract_min() = 0;
    virtual bool empty() = 0;
    virtual void clear() = 0;
    virtual ~priority_queue_inter() = default;
};

struct bin_heap : priority_queue_inter{
    int tam;
    vector<par> pq;

    void corrigeSubindo(){
        int i = tam-1;
        par aux;
        while(i>=1 && pq[(i-1)/2].first > pq[i].first){
            aux = pq[(i-1)/2];
            pq[(i-1)/2] = pq[i];
            pq[i] = aux;
            i = (i-1)/2;
        }
    }

    void corrigeDescendo(){
        int j = 0, f;
        par aux;
        while(2*j+1<tam){
            f = 2*j+1;

            if(f+1<tam && pq[f].first > pq[f+1].first) f=f+1;
            if(pq[j].first <= pq[f].first) j = tam;
            else{
                aux = pq[j];
                pq[j] = pq[f];
                pq[f] = aux;
                j = f;
            }

        }
    }

    void insert(int u, ll du, ll *w){
        pq.push_back({du,u});
        tam++;
        corrigeSubindo();
    }

    par extract_min(){
        par menor = pq[0];
        pq[0] = pq[tam-1];
        tam--;
        corrigeDescendo();
        pq.pop_back();
        return menor;
    }

    bool empty(){
        return tam == 0;
    }

    void clear(){
        pq.clear();
        tam = 0;
    }

};

struct heap_binario : priority_queue_inter{
    priority_queue<par, vector<par>, greater<par>> pq;

    void insert(int u, ll du, ll *w){
        pq.push(make_pair(du, u));
    }
    par extract_min(){
        par min = pq.top();
        pq.pop();
        return min;
    }

    bool empty(){
        return pq.empty();
    }

    void clear(){
        while(!pq.empty()) pq.pop();
    }

};

struct arvore_vp : priority_queue_inter{
    set<par> pq;
    
    void insert(int u, ll du, ll *w){
        pq.erase(make_pair(*w,u));        
        pq.insert(make_pair(du, u));
        *w = du;
    }
    par extract_min(){
        par min = *(pq.begin());
        pq.erase(min);
        return min;
    }

    bool empty(){
        return pq.empty();
    }

    void clear(){
        pq.clear();
    }

};

struct dial : priority_queue_inter{
    vector<list<int>> b;
    int nbuckets = -1;
    int a = 0, r = 0, sz = 0, c = 0;
    
    dial(int c_){
        c = c_;
        nbuckets = c + 1;
        b.assign(nbuckets, {});
    };

    void clear() {
        a = 0, r = 0, sz = 0;
        for(auto &l: b) l.clear();
    }
    void insert(int u, ll du, ll *w) {
        // assert(w <= c);
        int id = (a + *w) % nbuckets;
        b[id].push_back(u);
        sz++;
    }
    void update() {
        if(b[a].size()) return;

        int bg = a;
        do {
            a++;
            if(a == nbuckets) a = 0, r++;

            if(b[a].size()) return;
        } while(a != bg);
        printf("erro aqui : )\n");
        assert(false);
    }

    par extract_min() {
        update();
        int u = b[a].front();
        int du = r * nbuckets + a;
        b[a].pop_front();
        sz--;
        
        return {du, u};
    }

    bool empty() {
        return sz == 0;
    }

};

struct _2_lv_bkt : priority_queue_inter{
    vector<queue<par>> top_bucket, bottom_bucket;
 
    ll at = 0, ab = 0; // at = top bucker ativo, ab = bottom bucket ativo
    ll b_size = 0;     // tamanho dos buckets
    int sz = 0;        // quantidade de elementos na estrutura
 
    // inicia os buckets
    
    _2_lv_bkt(ll c){                  // c = maior peso
        b_size = sqrt(c + 1) + 1;     // tamanho dos buckets
        top_bucket.assign(b_size, {});
        bottom_bucket.assign(b_size, {});
    };
 
    void insert(int v, ll dist, ll *w){
        ll i = dist / b_size % b_size;   // se i = top bucket ativo, insere no bottom
        ll j = dist % b_size;            // se não, insere no top
    
        if (i == at && j >= ab) bottom_bucket[j].push({dist,v});
        else top_bucket[i].push({dist,v});
 
        sz++;
    }
 
    void update(){
        // procura o próximo bottom bucket não vazio
        while (ab < b_size && bottom_bucket[ab].empty()) ab++;
        if(ab < b_size) return;
 
        // Expand: se nao encontrar, distribui elementos de outro top bucket
        ll start = at;
        do {
            if(top_bucket[at].size()) break;
            at++;
            if(at == b_size) at = 0;
        }  while(at != start);
        if(!top_bucket[at].size()) return;
 
        // distribui no bottom_bucket apenas os atuais, ignorando as novas inserções
        int aux = top_bucket[at].size();
        ab = b_size;
        for(int i=0;i<aux;i++){
            auto a = top_bucket[at].front(); top_bucket[at].pop();
            ll nova_ab = a.first % b_size;
            ab = min(ab, nova_ab);
            bottom_bucket[nova_ab].push(a);  // insere no bottom bucket
        }
     }
 
    par extract_min(){
        update();
        par min_elem = bottom_bucket[ab].front();
        bottom_bucket[ab].pop();
        sz --;
        return min_elem;
    }
 
    bool empty() {
        return sz == 0;
    }

    void clear(){
        for(int i=0;i<b_size;i++){
            while(!top_bucket[i].empty()) top_bucket[i].pop();
            while(!bottom_bucket[i].empty()) bottom_bucket[i].pop();
        }
    }

};