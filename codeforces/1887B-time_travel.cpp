#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

const int INF = 1e9;

void solve(){
    int N, T; cin >> N >> T;

    vector<vector<pi> > G(N+1);
    for (int i=1; i<=T; ++i){
        int M; cin >> M;
        for (int j=0; j<M; ++j){
            int u, v; cin >> u >> v;

            G[u].push_back({v,i});
            G[v].push_back({u,i});
        }
    }

    vector<vector<int> > apps(T+1);
    int K; cin >> K;
    for (int i=0; i<K; ++i){
        int x; cin >> x;
        apps[x].push_back(i);
    }
    
    vector<int> dist(N+1, INF);
    dist[1] = 0;
    priority_queue<pi, vector<pi>, greater<pi> > pq;
    pq.push({0, 1});

    while (!pq.empty()){
        auto [d, u] = pq.top(); pq.pop();

        if (dist[u] < d) continue;

        for (auto [v, t] : G[u]){
            if (apps[t].empty()) continue;

            auto it = lower_bound(apps[t].begin(), apps[t].end(), d);
            if (it == apps[t].end()) continue;

            int nd = 1 + *it;
            if (dist[v] > nd){
                dist[v] = nd;
                pq.push({nd, v});
            }
        }
    }

    int res = dist[N];
    cout << (res == INF ? -1 : res) << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}