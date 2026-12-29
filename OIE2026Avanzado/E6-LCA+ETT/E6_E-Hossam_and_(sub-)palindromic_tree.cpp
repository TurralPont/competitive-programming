#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>
#define pii pair<int, pi>

void dfs(int u, int p, int & t, vector<vector<int> > & G, vector<int> & inT, vector<int> & outT, vector<int> & father){
    inT[u] = t++;
    father[u] = p;

    for (int v : G[u]){
        if (v == p) continue;
        dfs(v, u, t, G, inT, outT, father);
    }

    outT[u] = t++;
}

void solve(){
    int N; cin >> N;

    string s; cin >> s;

    vector<vector<int> > G(N);
    for (int i=0; i<N-1; ++i){
        int u, v; cin >> u >> v;
        --u; --v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    
    vector<int> inT(N), outT(N);
    vector<int> father(N);
    int time = 0;
    dfs(0, -1, time, G, inT, outT, father);

    vector<vector<int> > dist(N, vector<int>(N, -1));
    for (int i=0; i<N; ++i){
        queue<int> ady; ady.push(i);
        dist[i][i] = 0;

        while (!ady.empty()){
            int u = ady.front(); ady.pop();

            for (int v : G[u]){
                if (dist[i][v] == -1){
                    dist[i][v] = dist[i][u]+1;
                    ady.push(v);
                }
            }
        }
    }

    vector<pii> orderedPairs;
    for (int i=0; i<N; ++i){
        for (int j=i; j<N; ++j){
            orderedPairs.push_back(pii(dist[i][j], pi(i,j)));
        }
    }
    sort(orderedPairs.begin(), orderedPairs.end());

    vector<vector<int> > dp(N, vector<int>(N));
    for (pii par : orderedPairs){
        int u = par.second.first, v = par.second.second;
        if (inT[u] > inT[v]) swap(u,v);
        int d = par.first;
        char cu = s[u], cv = s[v];

        if (d == 0){
            dp[u][v] = dp[v][u] = 1;
            continue;
        } else if (d == 1){
            dp[u][v] = dp[v][u] = (cu == cv ? 2 : 1);
            continue;
        }

        int nu, nv;
        if (inT[u] < inT[v] && outT[v] < outT[u]){
            for (int w : G[u]){
                if (w == father[u]) continue;

                if (inT[w] < inT[v] && outT[v] < outT[w]){
                    nu = w;
                    break;
                }
            } 

            nv = father[v];
        } else {
            nv = father[v];
            nu = father[u];
        }

        if (cu == cv){
            dp[u][v] = dp[v][u] = dp[nu][nv] + 2;
        } else {
            dp[u][v] = dp[v][u] = max(dp[nu][v], dp[u][nv]);
        }
    }

    int res = 0;
    for (int i=0; i<N; ++i){
        for (int j=0; j<N; ++j){
            res = max(res, dp[i][j]);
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