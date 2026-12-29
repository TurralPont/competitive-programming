
#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

void dfs(int i, int p, int & res, vector<vector<int> > & G, vector<bool> & up, vector<int> & badCnt, vector<int> & badJ){
    if (up[i]) return;

    if (badCnt[i] == 1){
        dfs(badJ[i], i, res, G, up, badCnt, badJ);
        return;
    } else if (badCnt[i] > 1){
        return;
    }

    ++res;
    for (int j : G[i]){
        if (j==p) continue;
        dfs(j, i, res, G, up, badCnt, badJ);
    }
}

void dfsS2L(int i, int p, vector<vector<int> > & G, vector<int> & val, unordered_map<int, int> & total, vector<bool> & down, vector<bool> & up, vector<unordered_map<int, int> > & cnt, vector<bool> & subDown, vector<int> & badCnt, vector<int> & badJ){
    int heavy = -1;

    for (int j : G[i]){
        if (j==p) continue;

        dfsS2L(j, i, G, val, total, down, up, cnt, subDown, badCnt, badJ);

        if (heavy == -1 || cnt[j].size() > cnt[heavy].size()){
            heavy = j;
        }
    }

    for (int j : G[i]){
        if (j==p) continue;

        if (subDown[j] || cnt[j].find(val[i]) != cnt[j].end()){
            badCnt[i]++;
            badJ[i] = j;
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

    subDown[i] = down[i];
    for (int j : G[i]){
        if (j==p) continue;
        subDown[i] = (subDown[i] || subDown[j]);
    }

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

    vector<bool> down(N+1, false), up(N+1, false), subDown(N+1, false);
    vector<int> badCnt(N+1, 0), badJ(N+1, -1);
    vector<unordered_map<int, int> > cnt(N+1);

    dfsS2L(1, 1, G, val, total, down, up, cnt, subDown, badCnt, badJ);

    int res=0;
    dfs(1, 1, res, G, up, badCnt, badJ);

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}
