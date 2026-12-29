#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9;

int dfs(int i, vector<int> & isMax, vector<vector<int> > & G){
    if (G[i].empty()) return 1;

    int res = (isMax[i] ? INF : 0);
    for (int j : G[i]){
        int subDp = dfs(j, isMax, G);
        
        if (isMax[i]){
            res = min(res, subDp);
        } else {
            res += subDp;
        }
    }
    
    return res;
}

void solve(){
    int N; cin >> N;

    vector<int> isMax(N);
    for (int & b : isMax) cin >> b;

    vector<vector<int> > G(N);
    for (int i=1; i<N; ++i){
        int p; cin >> p;
        p--;

        G[p].push_back(i);
    }

    int K=0;
    for (int i=0; i<N; ++i){
        if (G[i].empty()){
            ++K;
        }
    }

    cout << K - dfs(0, isMax, G) + 1 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}