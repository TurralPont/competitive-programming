#include <iostream>
#include <vector>

using namespace std;

inline int log2_floor(int n){
    return __builtin_clz(1) - __builtin_clz(n);
}

struct sparse_table {
    int N, M;
    vector<vector<int> > Table;

    sparse_table(vector<int> vec) : N(vec.size()) {
        M = log2_floor(N);
        Table.assign(N, vector<int>(M+1));

        for (int i=0; i<N; ++i){
            Table[i][0] = vec[i];
        }

        for (int j=1; j<=M; ++j){
            for (int i=0; i+(1 << j)-1<N; ++i){
                Table[i][j] = min(Table[i][j-1], Table[i+(1 << (j-1))][j-1]);
            }
        }
    }

    int query(int a, int b){
        if (b < a) swap(a, b);
        int d = b-a+1;
        int lg = log2_floor(d);

        return min(Table[a][lg], Table[b-(1 << lg)+1][lg]);
    }
};

void dfs(int u, int p, int d, vector<vector<int> > & G, vector<int> & ETT, vector<int> & h){
    ETT.push_back(u);
    h[u] = d;

    for (int v : G[u]){
        if (v == p) continue;

        dfs(v, u, d+1, G, ETT, h);
        ETT.push_back(u);
    }
}

int getDist(int u, int v, sparse_table & RMQ, vector<int> & firstIx, vector<int> & height){
    int lcaDist = RMQ.query(firstIx[u], firstIx[v]);

    return  height[u] + height[v] - 2*lcaDist;
}

int eqMod2(int d, int k){
    return (d <= k) && (d%2 == k%2);
}

void solve(){
    int N; cin >> N;

    vector<vector<int> > G(N+1);
    for (int i=0; i<N-1; ++i){
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<int> ETT, h(N+1);
    dfs(1, -1, 0, G, ETT, h);
    int M = ETT.size();

    vector<int> firstIx(N+1, -1);
    for (int i=0; i<M; ++i){
        int node = ETT[i];
        if (firstIx[node] == -1){
            firstIx[node] = i;
        }
    }

    vector<int> aux(M);
    for (int i=0; i<M; ++i){
        int node = ETT[i];
        aux[i] = h[node];
    }

    sparse_table RMQ(aux);

    int Q; cin >> Q;
    while(Q--){
        int x, y, a, b, k; cin >> x >> y >> a >> b >> k;

        int d1 = getDist(a, b, RMQ, firstIx, h);
        int d2 = getDist(a, x, RMQ, firstIx, h) + 1 + getDist(y, b, RMQ, firstIx, h);
        int d3 = getDist(a, y, RMQ, firstIx, h) + 1 + getDist(x, b, RMQ, firstIx, h);

        cout << (eqMod2(d1, k) || eqMod2(d2, k) || eqMod2(d3, k) ? "YES\n" : "NO\n");
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}