#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9+7;

int pot(int a, int b){
    if (b == 0) return 1;

    int x = pot(a, b/2);
    int res = x*x%MOD;
    if (b & 1) res = res*a % MOD;

    return res;
}

void solve(){
    int N; cin >> N;

    vector<vector<int> > G(N+1);
    vector<int> gr(N+1, 0);
    for (int i=0; i<N-1; ++i){
        int u, v; cin >> u >> v;

        G[u].push_back(v);
        G[v].push_back(u);

        gr[u]++;
        gr[v]++;
    }
    G[1].push_back(0);
    gr[1]++;

    int leaves=0;
    for (int i=2; i<=N; ++i){
        if (gr[i] == 1) ++leaves;
    }

    if (leaves == 1){
        cout << pot(2, N) << '\n';
        return;
    } else if (leaves > 2){
        cout << "0\n";
        return;
    }


    int trunk=1;
    int u=1, p=0;
    while (gr[u] == 2){
        p = G[u][0] + G[u][1] - p;
        swap(u,p);
        ++trunk;
    }

    int path1=1;
    p = (G[u][0] == p ? G[u][1] : G[u][0]);
    swap(u,p);
    while (gr[u] == 2){
        p = G[u][0] + G[u][1] - p;
        swap(u,p);
        ++path1;
    }

    int path2 = N - trunk - path1;
    if (path1 < path2) swap(path1, path2);


    if (path1 == path2){
        cout << pot(2, trunk+1) << '\n';
    } else {
        int d = trunk + path1 - path2;
        cout << 3*pot(2, d-1) % MOD << '\n'; // 2^d + 2^d/2 = 2^d(1 + 1/2) = 2^d * 3 / 2 = 3 * 2^(d-1)
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}