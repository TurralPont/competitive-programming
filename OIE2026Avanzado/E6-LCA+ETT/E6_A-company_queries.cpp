#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

inline int log2_floor(int n){
    return __builtin_clz(1) - __builtin_clz(n);
}

struct sparse_table {
    int N, M;
    vector<vector<pi> > Table;

    sparse_table(vector<pi> vec) : N(vec.size()) {
        M = log2_floor(N);
        Table.assign(N, vector<pi>(M+1));

        for (int i=0; i<N; ++i){
            Table[i][0] = vec[i];
        }

        for (int j=1; j<=M; ++j){
            for (int i=0; i+(1 << j)-1<N; ++i){
                Table[i][j] = min(Table[i][j-1], Table[i+(1 << (j-1))][j-1]);
            }
        }
    }

    pi query(int a, int b){
        if (b < a) swap(a, b);
        int d = b-a+1;
        int lg = log2_floor(d);

        return min(Table[a][lg], Table[b-(1 << lg)+1][lg]);
    }
};

void dfs(int u, int d, vector<vector<int> > & G, vector<int> & ETT, vector<int> & h){
    ETT.push_back(u);
    h[u] = d;

    for (int v : G[u]){
        dfs(v, d+1, G, ETT, h);
        ETT.push_back(u);
    }
}

void solve(){
    int N, Q; cin >> N >> Q;

    vector<vector<int> > G(N+1);
    for (int i=2; i<=N; ++i){
        int p; cin >> p;
        G[p].push_back(i);
    }

    vector<int> ETT, h(N+1);
    dfs(1, 0, G, ETT, h);
    int M = ETT.size();

    vector<int> firstIx(N+1, -1);
    for (int i=0; i<M; ++i){
        int node = ETT[i];
        if (firstIx[node] == -1){
            firstIx[node] = i;
        }
    }

    vector<pi> aux(M);
    for (int i=0; i<M; ++i){
        int node = ETT[i];
        aux[i] = pi(h[node], node);
    }

    sparse_table RMQ(aux);

    while(Q--){
        int a, b; cin >> a >> b;

        cout << RMQ.query(firstIx[a], firstIx[b]).second << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}