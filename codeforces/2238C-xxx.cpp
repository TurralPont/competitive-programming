#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

pi dfs(int u, vector<vector<int> > & G){
    int res=1;
    int mx1=0, mx2=0;
    for (int v : G[u]){
        auto [p, d] = dfs(v, G);
        res += p;

        if (d >= mx1){
            mx2 = mx1;
            mx1 = d;
        } else if (d > mx2){
            mx2 = d;
        }
    }
    res += mx2;

    return {res, mx1+1};
}

void solve(){
    int N; cin >> N;
    
    vector<vector<int>> G(N+1);
    for(int i = 2; i <= N; i++){
        int p; cin >> p;
        G[p].push_back(i);
    }
    
    cout << dfs(1, G).first << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}