#include <iostream>
#include <vector>

using namespace std;

void solve(){
    int P; cin >> P;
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

    for (int i=1; i<=N; ++i){
        
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}