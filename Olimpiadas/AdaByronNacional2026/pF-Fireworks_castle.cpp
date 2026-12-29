#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

#define int long long
#define pi pair<int,int>

pi dfs(int u, bool & okay, vector<vector<int> > & G){
    if (!okay) return {-1,-1};

    int k = G[u].size();
    if (k == 0){
        return {0,1};
    }

    if (k == 1){
        auto [dMn, dMx] = dfs(G[u][0], okay, G);

        if (dMx != 1){
            okay = false;
        }

        return {dMn+1, dMx+1};
    }

    int v1 = G[u][0], v2 = G[u][1];
    auto [d1Mn, d1Mx] = dfs(v1, okay, G); // mn -> worst leaf possible doesnt work
    auto [d2Mn, d2Mx] = dfs(v2, okay, G);

    if (abs(d1Mn - d2Mx) > 1 || abs(d2Mn - d1Mx) > 1 || abs(d1Mx - d2Mx) > 1){
        okay = false;
        return {-1,-1};
    }

    int d1 = max(d1Mn, d2Mx); // affected light on v1
    int d2 = max(d2Mn, d1Mx); // on v2
    int d3 = max(d1Mx, d2Mx); // we dont care about affected

    return {min(d1, d2)+1, d3+1};
}

void solve(){
    int N; cin >> N;

    vector<vector<int> > G(N+1);
    for (int i=1; i<=N; ++i){
        int k; cin >> k;
        while (k--){
            int j; cin >> j;
            G[i].push_back(j);
        }
    }

    bool res=true;
    auto [d1, d2] = dfs(1, res, G);
    cout << (res ? "SI\n" : "NO\n");
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}