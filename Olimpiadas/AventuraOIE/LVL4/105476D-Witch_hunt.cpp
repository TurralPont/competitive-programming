#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

struct DSU {
    vector<int> p;

    DSU (int sz) : p(sz, -1) {}

    int find(int i){
        return (p[i] < 0 ? i : p[i] = find(p[i]));
    }

    int size(int i){
        return (p[i] < 0 ? -p[i] : -1);
    }

    void merge(int i, int j){
        int x = find(i), y = find(j);
        if (x == y) return;

        
        if (p[x] < p[y]) swap(x,y);
        p[y] += p[x];
        p[x] = y;
    }
};

bool dfs(int i, int k, int & a, int & b, vector<int> & colors, vector<vector<int> > & G, vector<int> & size){
    if (colors[i] != -1){
        return colors[i] == k;
    }
    colors[i] = k;

    if (k == 0){
        a += size[i];
    } else {
        b += size[i];
    }

    for (int j : G[i]){
        if (!dfs(j, k^1, a, b, colors, G, size)){
            return false;
        }
    }

    return true;
}

void solve(){
    int N, M; cin >> N >> M;

    DSU Groups(N);
    vector<pi> edges;
    for (int i=0; i<M; ++i){
        int r, u, v; cin >> r >> u >> v;

        if (r == 1){
            Groups.merge(u,v);
        } else if (r == 2){
            edges.push_back(pi(u,v));
        }
    }

    vector<vector<int> > G(N);
    vector<int> size(N);
    for (int i=0; i<N; ++i){
        size[i] = Groups.size(i);
    }

    for (auto [a,b] : edges){
        int u = Groups.find(a), v = Groups.find(b);

        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<int> colors(N, -1);
    int res=0;
    for (int i=0; i<N; ++i){
        if (size[i] == -1 || colors[i] != -1) continue;

        int a=0, b=0;
        if (!dfs(i, 0, a, b, colors, G, size)){
            cout << "-1\n";
            return;
        }

        res += min(a,b);
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}