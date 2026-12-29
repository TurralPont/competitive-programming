#include <iostream>
#include <vector>
#include <map>
#include <queue>

using namespace std;

#define int long long
#define pi pair<int,int>
#define pii pair<int, pi>

const int INF = 3e18;

void solve(){
    int N, M; cin >> N >> M;

    vector<vector<pi> > G(N);
    for (int i=0; i<M; ++i){
        int u, v, w; cin >> u >> v >> w;

        G[u].push_back(pi(v, w));
    }

    vector<map<int, int> > dist(N); // dist[node][nd] = rd (nd = normal distance, rd = normal distance)
    dist[0][0] = 0;
    priority_queue<pii, vector<pii>, greater<pii> > pq;
    pq.push(pii(0, pi(0, 0))); // (rd, (nd, u))

    while (!pq.empty()){ 
        auto [rd, pos] = pq.top(); pq.pop();
        auto [nd, u] = pos;

        if (dist[u].count(nd) && dist[u][nd] < rd) continue;

        for (auto [v, w] : G[u]){ // (rd, nd) -> (rd+nd+w, nd+w)
            int nwRd = rd+nd+w;
            int nwNd = nd+w;

            auto prevDist = dist[v].upper_bound(nwNd);

            if (prevDist == dist[v].begin() || (*prev(prevDist)).second > nwRd){
                dist[v][nwNd] = nwRd;
                pq.push(pii(nwRd, pi(nwNd, v)));
            }
        }
    }

    for (int i=1; i<N; ++i){
        int res=INF;

        for (auto [nd, rd] : dist[i]){
            res = min(res, rd);
        }

        cout << (res == INF ? -1 : res);
        if (i != N-1) cout << ' ';
    }
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}