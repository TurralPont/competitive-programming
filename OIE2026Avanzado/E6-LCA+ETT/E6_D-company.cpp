#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

const int INF = 1e9;

inline int log2_floor(int n){
    return 31 - __builtin_clz(n);
}

struct lims {
    pi l1, l2;
    pi r1, r2;

    lims(int v, int i){
        l1 = {v, i};
        l2 = {INF, -1};
        r1 = {v, i};
        r2 = {-INF, -1};
    }

    lims(){
        l1 = {INF, -1};
        l2 = {INF, -1};
        r1 = {-INF, -1};
        r2 = {-INF, -1};
    }
};

lims operator+(lims a, lims b){
    lims res;

    pi lv[4] = {a.l1, a.l2, b.l1, b.l2};
    sort(lv, lv+4);
    res.l1 = lv[0];
    res.l2 = {INF, -1};
    for(int i=1;i<4;i++){
        if(lv[i].second != res.l1.second){
            res.l2 = lv[i];
            break;
        }
    }

    pi rv[4] = {a.r1, a.r2, b.r1, b.r2};
    sort(rv, rv+4, greater<pi>());
    res.r1 = rv[0];
    res.r2 = {-INF, -1};
    for(int i=1;i<4;i++){
        if(rv[i].second != res.r1.second){
            res.r2 = rv[i];
            break;
        }
    }

    return res;
}

struct sparse_table_lims {
    int N, M;
    vector<vector<lims>> Table;

    sparse_table_lims(vector<int> vec){
        N = vec.size();
        M = log2_floor(N);
        Table.assign(N, vector<lims>(M+1));

        for(int i=0;i<N;i++){
            Table[i][0] = lims(vec[i], i);
        }

        for(int j=1;j<=M;j++){
            for(int i=0;i + (1<<j) <= N;i++){
                Table[i][j] = Table[i][j-1] + Table[i + (1<<(j-1))][j-1];
            }
        }
    }

    lims query(int a, int b){
        if(b < a) swap(a, b);
        int d = b - a + 1;
        int lg = log2_floor(d);
        return Table[a][lg] + Table[b - (1<<lg) + 1][lg];
    }
};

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
    sparse_table_lims Limits(firstIx);

    while(Q--){
        int l, r; cin >> l >> r;

        lims range = Limits.query(l,r);

        int l1 = range.l1.first, r1 = range.r2.first, exc1 = ETT[range.r1.first];
        int op1 = RMQ.query(l1, r1).first;

        int l2 = range.l2.first, r2 = range.r1.first, exc2 = ETT[range.l1.first];
        int op2 = RMQ.query(l2, r2).first;

        if (op1 > op2){
            cout << exc1 << ' ' << op1 << '\n';
        } else {
            cout << exc2 << ' ' << op2 << '\n';
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}