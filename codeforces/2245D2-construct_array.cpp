#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define pi pair<int,int>

const int mult[2] = {-1, +1};

void solve(){
    int N, M; cin >> N >> M;

    vector<vector<pi> > G(N+1);
    vector<vector<int> > grade(N+1, vector<int>(2,0));
    for (int i=0; i<M; ++i){
        int o, u, v; cin >> o >> u >> v;
        --o;

        G[u].push_back({v,o});
        G[v].push_back({u,o});
        grade[u][o]++;
        grade[v][o]++;
    }

    queue<int> q;
    int K=N;
    vector<int> res(N+1, 0);
    for (int i=1; i<=N; ++i){
        if (grade[i][0] == 0){
            q.push(i);
        } else if (grade[i][1] == 0){
            q.push(i);
        }
    }

    while (!q.empty()){
        int u = q.front(); q.pop();

        if (res[u] != 0) continue;

        res[u] = (K--) * (grade[u][0] == 0 ? -1 : 1);

        for (auto [v, o] : G[u]){
            grade[v][o]--;

            if (res[v] == 0 && grade[v][o] == 0){
                q.push(v);
            }
        }
    }

    if (K!=0){
        cout << "NO\n";
        return;
    }

    cout << "YES\n";
    for (int i=1; i<=N; ++i){
        cout << res[i] << ' ';
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}