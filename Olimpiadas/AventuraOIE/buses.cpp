#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <string>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

void solve(){
    int N, M; cin >> N >> M;
    string s; cin >> s;
    
    vector<vector<pi> > G(N+1), H(N+1);
    vector<int> outDegree(N+1, 0);
    for (int i=0; i<M; ++i){
        int u, v, w; cin >> u >> v >> w;

        if (u == N) continue;

        G[u].push_back(pi(v,w));
        H[v].push_back(pi(u,w));
        outDegree[u]++;
    }
    
    vector<int> dist(N+1, INF);
    dist[N] = 0;
    priority_queue<pi, vector<pi>, greater<pi> > pq;
    pq.push(pi(0, N));
    
    while (!pq.empty()){
        auto [c, u] = pq.top(); pq.pop();
        
        if (c == -1){
            dist[u] = 0;
            for (auto [v, w] : G[u]){
              dist[u] = max(dist[u], dist[v]+w);
            }
            
            c = dist[u];
        }

        if (c > dist[u]) continue;
        
        for (auto [v, w] : H[u]){
            if (s[v-1] == 'R' && dist[v] > dist[u]+w){
                dist[v] = dist[u]+w;
                pq.push(pi(dist[v], v));
            } else if (s[v-1] == 'V'){
                outDegree[v]--;
              
                if (outDegree[v] == 0){
                    pq.push(pi(-1, v));
                }
            }
        }
    }

    int res = dist[1];
    if (res >= INF){
        cout << "INFINITO\n";
    } else {
        cout << res << '\n';
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
  
    int T; cin >> T;
    while(T--) solve();
    return 0;
}