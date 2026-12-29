#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long

bool dfs(int i, int p, vector<vector<int> > & G, vector<int> & distVlad, vector<int> & distFriends){
    if (distVlad[i] >= distFriends[i])  {
        return false;
    } else if (G[i].size() == 1 && i != 0){
        return true;
    }

    bool res = false;
    for (int j : G[i]){
        if (j == p) continue;

        res |= dfs(j, i, G, distVlad, distFriends);
    }

    return res;
}

void solve(){
    int N, K; cin >> N >> K;

    vector<int> friends(K);
    for (int i=0; i<K; ++i){
        int x; cin >> x;
        friends[i] = x-1;
    }

    vector<vector<int> > G(N);
    for (int i=0; i<N-1; ++i){
        int u, v; cin >> u >> v;
        u--; v--;

        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<int> distVlad(N,-1); distVlad[0] = 0;
    queue<int> q; q.push(0);
    while(!q.empty()){
        int u = q.front(); q.pop();

        for (int v : G[u]){
            if (distVlad[v] == -1){
                distVlad[v] = distVlad[u]+1;
                q.push(v);
            }
        }
    }

    vector<int> distFriends(N,-1);
    for (int x : friends){
        distFriends[x] = 0;
        q.push(x);
    }
    while(!q.empty()){
        int u = q.front(); q.pop();

        for (int v : G[u]){
            if (distFriends[v] == -1){
                distFriends[v] = distFriends[u]+1;
                q.push(v);
            }
        }
    }
    
    bool res = dfs(0, -1, G, distVlad, distFriends);
    cout << (res ? "YES\n" : "NO\n");
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}