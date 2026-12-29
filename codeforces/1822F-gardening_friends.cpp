#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long

int dfs(int i, int p, int & res, vector<vector<int> > & G, vector<int> & dist, int K, int C){
    int mx1=-1, mx2=-1;

    for (int j : G[i]){
        if (j == p) continue;

        int nw = dfs(j, i, res, G, dist, K, C);
        if (nw > mx1){
            mx2 = mx1;
            mx1 = nw;
        } else if (nw > mx2){
            mx2 = nw;
        }
    }
    ++mx1; // the new edge
    ++mx2;

    int ans = (mx1+mx2)*K - (dist[i]+mx2)*C;
    res = max(res, ans);

    return mx1;
}

void solve(){
    int N, K, C; cin >> N >> K >> C;

    vector<vector<int> > G(N);
    for (int i=0; i<N-1; ++i){
        int u, v; cin >> u >> v;
        u--; v--;

        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<int> dist(N,-1); dist[0] = 0;
    queue<int> q; q.push(0);
    while(!q.empty()){
        int u = q.front(); q.pop();

        for (int v : G[u]){
            if (dist[v] == -1){
                dist[v] = dist[u]+1;
                q.push(v);
            }
        }
    }

    if (C >= K){
        int d=0;
        for (int n : dist){
            d = max(d,n);
        }

        cout << d*K << '\n';
        return;
    }

    int res = 0;
    dfs(0, -1, res, G, dist, K, C);

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}