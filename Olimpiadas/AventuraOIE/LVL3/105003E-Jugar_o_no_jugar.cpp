#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long

#define pi pair<int,int>
#define pii pair<pi, int>

pi operator+(pi a, int k){
    return pi(a.first+k, a.second);
}

const int INF = 3e18;

void solve(){
    int N, M; cin >> N >> M;

    vector<vector<pii> > G(N);
    vector<vector<pii> > keys(N);
    for (int i=0; i<M; ++i){
        int u, v, w, c; cin >> u >> v >> w >> c;
        --u; --v; --c;

        G[u].push_back(pii(pi(w,c), v));
        G[v].push_back(pii(pi(w,c), u));

        if (c != -1) keys[c].push_back(pii(pi(u,v), w));
    }
    
    priority_queue<pii, vector<pii>, greater<pii> > pq; // -1 -> J, 1 -> H
    vector<pi> dist(N, pi(INF, 0));
    vector<bool> visited(N, false);

    int H; cin >> H;
    for (int i=0; i<H; ++i){
        int u; cin >> u;
        --u;

        pq.push(pii(pi(0,1), u));
        dist[u] = pi(0,1);
        visited[u] = true;
    }

    int J; cin >> J;
    for (int i=0; i<J; ++i){
        int u; cin >> u;
        --u;

        pq.push(pii(pi(0,-1), u));
        dist[u] = pi(0,-1);
        visited[u] = true;
    }

    while (!pq.empty()){
        auto [d, u] = pq.top(); pq.pop();

        if (d > dist[u]) continue; 
        visited[u] = true;

        int p = dist[u].second;

        for (auto [wc, v] : G[u]){ 
            auto [w,c] = wc;
            
            if (dist[u]+w < dist[v] && (c == -1 || (dist[c].second == p && visited[c]))){
                dist[v] = dist[u]+w;
                pq.push(pii(dist[v], v));
            }
        }

        for (auto [nodes, w] : keys[u]){
            auto [a,b] = nodes;

            if (dist[a].second != p  || dist[a] > dist[b]){
                swap(a,b);
            }

            if (dist[a].second != p) continue;

            if (max(dist[a], d)+w < dist[b] && visited[a]){
                dist[b] = max(dist[a], d)+w;
                pq.push(pii(dist[b], b));
            }
        }
    }

    J=0; H=0;
    for (auto [d, p] : dist){
        if (p == 1){
            ++H;
        } else if (p == -1){
            ++J;
        }
    }

    if (J > H){
        cout << "La hora de juego\n";
        cout << J - H << '\n';
    } else {
        cout << "Hasta luego Huize, es la hora de Olivia\n";
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}