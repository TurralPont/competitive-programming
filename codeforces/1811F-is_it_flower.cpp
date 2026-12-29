#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

const int INF = 1e9;

int dfsLoop(int u, int p, int O, int val, vector<vector<int> > & G, vector<int> & gr){
    for (int v : G[u]){
        if (v == p) continue;

        if (v == O){
            return 1;
        } else if (gr[v] == val){
            return dfsLoop(v, u, O, val, G, gr) + 1;
        } 
    }

    return -INF;
}

void solve(){
    int N, M; cin >> N >> M;

    vector<vector<int> > G(N+1);
    vector<int> gr(N+1, 0);
    for (int i=0; i<M; ++i){
        int u, v; cin >> u >> v;

        gr[u]++;
        gr[v]++;

        G[u].push_back(v);
        G[v].push_back(u);
    }

    int K = sqrt(N);
    if (N != K*K || K <= 2){
        cout << "NO\n";
        return;
    }

    int pos=-1;
    for (int i=1; i<=N; ++i){
        if (gr[i] == 4){
            pos = i;
            break;
        }
    }

    if (pos == -1){
        cout << "NO\n";
        return;
    }

    int D = dfsLoop(pos, -1, pos, 4, G, gr);
    if (D != K){
        cout << "NO\n";
        return;
    }

    for (int i=1; i<=N; ++i){
        if (gr[i] != 4) continue;

        int d = dfsLoop(i, -1, i, 2, G, gr);
        if (d != K){
            cout << "NO\n";
            return;
        }
    }

    cout << "YES\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}