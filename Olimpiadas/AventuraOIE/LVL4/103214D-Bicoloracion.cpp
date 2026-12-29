#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

bool dfs(int i, int D, int k, vector<int> & colors, vector<vector<pi> > & G){
    if (colors[i] != -1){
        return colors[i] == k;
    }
    colors[i] = k;

    for (auto [j, w] : G[i]){
        if (w >= D) continue;

        if (!dfs(j, D, k^1, colors, G)){
            return false;
        }
    }

    return true;
}

bool isBipartite(int D, vector<vector<pi> > & G, int & N){
    vector<int> colors(N, -1);

    for (int i=0; i<N; ++i){
        if (colors[i] == -1 && !dfs(i, D, 0, colors, G)){
            return false;
        }
    }

    return true;
}

void solve(){
    int N, M; cin >> N >> M;

    vector<vector<pi> > G(N);
    for (int i=0; i<M; ++i){
        int u, v, w; cin >> u >> v >> w;

        G[u].push_back(pi(v, w));
        G[v].push_back(pi(u, w));
    }

    int mnTwoPath=INF;
    for (int i=0; i<N; ++i){ // D <= a+b
        int f=INF, s=INF;
        for (auto [j, w] : G[i]){
            if (w <= f){
                s = f;
                f = w;
            } else if (w < s){
                s = w;
            }
        }

        mnTwoPath = min(mnTwoPath, f+s);
    }

    if (mnTwoPath == INF){
        cout << "INF\n";
        return;
    }

    int l=0, r=mnTwoPath+1, mid; // l possible, r not
    while (l+1 < r){
        mid = (l+r)/2;

        if (isBipartite(mid, G, N)){
            l = mid;
        } else {
            r = mid;
        }
    }

    cout << l << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}