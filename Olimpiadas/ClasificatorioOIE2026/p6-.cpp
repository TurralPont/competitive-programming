#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

void dfs(int i, bool prev, vector<bool> & visited, vector<bool> & state, vector<vector<int> > & G){
    if (visited[i]) return;
    visited[i] = true;

    state[i] = prev ^1;
    for (int j : G[i]){
        dfs(j, prev ^1, visited, state, G);
    }
}

void solve(){
    int N, K; cin >> N >> K;

    K = min(K, N-K);

    vector<vector<int> > G(N);
    vector<int> grad(N,0);

    vector<pi> edges(N-1);
    for (int i=0; i<N-1; ++i){
        int u, v; cin >> u >> v;
        --u; --v;
        edges[i] = pi(u,v);
    } 

    int res=0;
    for (int i=0; i<(1<<N); ++i){
        if (__builtin_popcount(i) != K) continue;

        int act=0;
        for (auto [u, v] : edges){
            if ((bool)(i & (1 << u)) != (bool)(i & (1 << v))){
                ++act;
            }
        }
        res = max(res, act);
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}