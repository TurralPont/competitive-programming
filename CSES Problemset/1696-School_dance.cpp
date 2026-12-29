#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

bool dfsMBM(int u, vector<vector<int> > & G, vector<int> & match, vector<bool> & visited){
    if (visited[u]) return false;
    visited[u] = true;

    for (int v : G[u]){
        if (match[v] == -1 || dfsMBM(match[v], G, match, visited)){
            match[v] = u;
            return true;
        }
    }

    return false;
}

void solve(){
    int N, M, K; cin >> N >> M >> K;

    vector<vector<int> > G(N+1);
    for (int i=0; i<K; ++i){
        int u, v; cin >> u >> v;
        G[u].push_back(v);
    }

    vector<int> match(M+1, -1);
    vector<bool> visited;
    for (int i=1; i<=N; ++i){
        visited.assign(N+1, false);
        dfsMBM(i, G, match, visited);
    }

    int R=0;
    vector<pi> res;
    for (int i=1; i<=M; ++i){
        if (match[i] != -1){
            ++R;
            res.push_back({match[i], i});
        }
    }

    cout << R << '\n';
    for (auto [u, v] : res){
        cout << u << ' ' << v << '\n';
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}