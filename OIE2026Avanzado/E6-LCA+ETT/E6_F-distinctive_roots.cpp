
#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

void dfs(int i, int p, int & res, vector<vector<int> > & G, vector<bool> & down, vector<bool> & up){
    if (up[i]) return;

    int bad=0, badJ;
    for (int j : G[i]){
        if (j==p) continue;

        if (down[j]){
            bad++;
            badJ = j;
        }
    }

    if (bad == 1){
        dfs(badJ, i, res, G, down, up);
        return;
    } else if (bad > 1){
        return;
    }

    ++res;
    for (int j : G[i]){
        if (j==p) continue;
        dfs(j, i, res, G, down, up);
    }
}

void dfsS2L(int i, int p, vector<vector<int> > & G, vector<int> & val, unordered_map<int, int> & total, vector<bool> & down, vector<bool> & up, vector<unordered_map<int, int> > & cnt){
    int heavy = -1;

    for (int j : G[i]){
        if (j==p) continue;

        dfsS2L(j, i, G, val, total, down, up, cnt);

        if (heavy == -1 || cnt[j].size() > cnt[heavy].size()){
            heavy = j;
        }
    }

    if (heavy != -1){
        cnt[i].swap(cnt[heavy]);
    }

    for (int j : G[i]){
        if (j==p || j==heavy) continue;

        for (auto it=cnt[j].begin(); it!=cnt[j].end(); ++it){
            cnt[i][it->first] += it->second;
        }

        cnt[j].clear();
    }

    down[i] = (cnt[i].find(val[i]) != cnt[i].end());
    cnt[i][val[i]]++;
    up[i] = (total[val[i]] > cnt[i][val[i]]);
}

void solve(){
    int N; cin >> N;

    vector<vector<int> > G(N+1);
    vector<int> val(N+1);
    unordered_map<int, int> total;
    for (int i=1; i<=N; ++i){
        cin >> val[i];
        total[val[i]]++;
    }

    for (int i=0; i<N-1; ++i){
        int u, v; cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<bool> down(N+1, false), up(N+1, false);
    vector<unordered_map<int, int> > cnt(N+1);
    dfsS2L(1, 1, G, val, total, down, up, cnt);

    int res=0;
    dfs(1, 1, res, G, down, up);

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}
