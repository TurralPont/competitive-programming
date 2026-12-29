#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

#define int long long
#define pi pair<int,int>

pi operator+(pi a, pi b){
    return pi(a.first + b.first, a.second + b.second);
}

const int INF = 1e9;

int getRes(pi par){
    auto [a,b] = par;
    if (a < 0 || b < 0){
        return -1;
    } else {
        return max(a,b);
    }
}

struct DSU {
    int N;
    vector<int> p;

    DSU(int sz) : N(sz), p(N, -1) {}

    int find(int i){
        return p[i] < 0 ? i : p[i] = find(p[i]);
    }

    bool related(int i, int j){
        return find(i) == find(j);
    }

    void merge(int i, int j){
        int x = find(i), y = find(j);

        if (x == y) return;

        if (p[y] > p[x]) swap(x,y);

        p[y] += p[x];
        p[x] = y;
    }

    int size(int i){
        return (p[i] < 0 ? -p[i] : -1);
    }
};

pi DFS(int i, int col, vector<vector<int> > & G, vector<int> & color, vector<int> & nodeSize){
    if (color[i] != 0){
        return (color[i] == col ? pi(0,0) : pi(-INF, -INF));
    }
    color[i] = col;

    pi res = pi(0,0);
    if (col == 1){
        res.first = nodeSize[i];
    } else {
        res.second = nodeSize[i];
    }

    for (int j : G[i]){
        res = res + DFS(j, -col, G, color, nodeSize);
    }

    return res;
}

void solve(){
    int N, M; cin >> N >> M;

    DSU Equals(N);
    vector<pi> edges;
    for (int i=0; i<M; ++i){
        int u, v; cin >> u >> v;
        --u; --v;
        string s; cin >> s;

        if (s[0] == 'c'){
            Equals.merge(u, v);
        } else {
            edges.push_back(pi(u,v));
        }
    }

    unordered_map<int,int> id;
    vector<int> nodeSize;
    int K=0;
    for (int i=0; i<N; ++i){
        int sz = Equals.size(i);
        if (sz == -1) continue;

        id[i] = K;
        nodeSize.push_back(sz);
        ++K;
    }

    vector<vector<int> > G(K);
    for (auto [i, j] : edges){
        int u = id[Equals.find(i)], v = id[Equals.find(j)];

        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<int> color(K, 0);
    int res=0;
    for (int i=0; i<K; ++i){
        if (color[i] == 0){
            int imp = getRes(DFS(i, 1, G, color, nodeSize));

            if (imp == -1){
                cout << "-1\n";
                return;
            }
            res += imp;
        }
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}

/*
BIPARTITE GRAPH.

imp. --> different
crew. --> same

DSU with crewmates and we create a graph 
with those "SCC" and imposters as
edges.

Then, each node has a value w, the size of its "SCC".
For each connected component, we see wther it is
bipartite and in case it is, we get the maximum
amount of "red" (imposters) nodes by running a DFS
and checking the two possible colorings.
*/