#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 3e18;

inline int log2_ceil(int n){
    return __builtin_clz(1) - __builtin_clz(n) + (__builtin_popcount(n) != 1);
}

inline int L(int n){
    return 2*n;
}

inline int R(int n){
    return 2*n+1;
}

struct segment_tree {
    int N, numElements;
    vector<int> st;

    segment_tree(vector<int> vec) : numElements(vec.size()) {
        N = (1 << log2_ceil(numElements));
        st.assign(2*N, 0);

        for (int i=0; i<numElements; ++i){
            st[i+N] = vec[i];
        }
        for (int i=N-1; i>=1; --i){
            st[i] = st[L(i)] + st[R(i)];
        }
    }

    void update(int node, int l, int r, int pos, int val){
        if (pos < l || r < pos) return;

        if (l == r){
            st[node] = val;
            return;
        }

        int m = (l+r)/2;
        if (pos <= m){
            update(L(node), l, m, pos, val);
        } else {
            update(R(node), m+1, r, pos, val);
        }

        st[node] = st[L(node)] + st[R(node)];
    }

    void update(int pos, int val){
        update(1, 0, N-1, pos, val);
    }

    int query(int node, int l, int r, int a, int b){
        if (b < l || r < a) return 0;

        if (a <= l && r <= b){
            return st[node];
        }

        int m = (l+r)/2;
        return query(L(node), l, m, a, b) + query(R(node), m+1, r, a, b);
    }

    int query(int a, int b){
        return query(1, 0, N-1, a, b);
    }
};

void dfs(int u, int p, int & t, vector<vector<int> > & G, vector<int> & ETT, vector<int> & inT, vector<int> & outT){
    ETT.push_back(u);
    inT[u] = t++;

    for (int v : G[u]){
        if (v == p) continue;
        dfs(v, u, t, G, ETT, inT, outT);
    }

    ETT.push_back(u);
    outT[u] = t++;
}

void solve(){
    int N, Q; cin >> N >> Q;

    vector<int> val(N+1);
    for (int i=1; i<=N; ++i){
        cin >> val[i];
    }

    vector<vector<int> > G(N+1);
    for (int i=0; i<N-1; ++i){
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<int> ETT, inT(N+1), outT(N+1);
    int time = 0;
    dfs(1, -1, time, G, ETT, inT, outT);
    int M = ETT.size();

    vector<int> aux(M);
    for (int i=0; i<M; ++i){
        int node = ETT[i];
        aux[i] = val[node];
    }
   
    segment_tree ST(aux);

    while(Q--){
        int type; cin >> type;

        if (type == 1){
            int s, x; cin >> s >> x;
            int p1 = inT[s], p2 = outT[s];

            ST.update(p1, x);
            ST.update(p2, x);
        } else if (type == 2){
            int s; cin >> s;
            int a = inT[s], b = outT[s];
            
            cout << ST.query(a,b)/2 << '\n';
        }
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}