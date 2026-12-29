#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define int long long

struct fenwick_tree {
    int N;
    vector<int> BIT;

    fenwick_tree (int sz) : N(sz), BIT(sz+1, 0) {}

    void update(int pos, int val){
        while (pos < N){
            BIT[pos] += val;
            pos = pos | (pos+1);
        }
    }

    void updateRange(int pos, int val){
        update(0, +val);
        update(pos+1, -val);
    }

    int get(int pos){
        int res = 0;
        while (pos >= 0){
            res += BIT[pos];
            pos = (pos & (pos+1)) - 1;
        }
        return res;
    }
};

bool dfsRoot(int i, vector<int> & p, vector<int> & visited, vector<int> & loopNodes){
    if (visited[i] >= 1) return false;
    if (visited[i] == -1){
        int j=p[i];
        while(j != i){
            loopNodes.push_back(j);
            visited[j] = 1;
            j = p[j];
        }
        loopNodes.push_back(i);

        visited[i] = 2;
        return true;
    }

    visited[i] = -1;
    bool res = dfsRoot(p[i], p, visited, loopNodes);
    if (visited[i] != 2) visited[i] = 1;

    return res;
}

int dfsSz(int i, vector<vector<int> > & G, vector<int> & subTreeSz){
    int res = 1;

    for (int j : G[i]){
        res += dfsSz(j, G, subTreeSz);
    }
    
    return subTreeSz[i] = res;
}

void dfs(int i, vector<vector<int> > & G, vector<int> & subTreeSz, vector<int> & numTazos, vector<int> & res, map<int,int> & tazos, int & zeroIx, int & diffTazos){
    int heavyJ=-1;
    for (int j : G[i]){
        if (heavyJ == -1 || subTreeSz[j] > subTreeSz[heavyJ]){
            heavyJ = j;
        }
    }

    if (heavyJ == -1){
        zeroIx = 0;
        if (numTazos[i] > 1) {
            tazos[numTazos[i]-1] = 1;
            diffTazos = 1;
        } else {
            diffTazos = 0;
        }

        res[i] = 1;
        return;
    }

    dfs(heavyJ, G, subTreeSz, numTazos, res, tazos, zeroIx, diffTazos);

    for (int j : G[i]){
        if (j == heavyJ) continue;

        int subZeroIx, subDiffTazos;
        map<int,int> subTazos;
        dfs(j, G, subTreeSz, numTazos, res, subTazos, subZeroIx, subDiffTazos);

        for (auto [numTz, cnt] : subTazos){
            tazos[numTz - subZeroIx + zeroIx] += cnt;
        }

        diffTazos += subDiffTazos;
    }

    ++diffTazos;
    tazos[numTazos[i] + zeroIx] += 1;

    res[i] = diffTazos;
    ++zeroIx;
    diffTazos -= tazos[zeroIx];
}

void solve(){
    int N; cin >> N;

    vector<int> numTazos(N);
    for (int & x : numTazos) cin >> x;

    vector<int> p(N); // a quién das
    for (int & x : p) cin >> x;

    vector<vector<int> > loopNodes(1, vector<int>()); 
    int M=0;
    vector<int> roots, visited(N, 0);
    for (int i=0; i<N; ++i){
        if (dfsRoot(i, p, visited, loopNodes[M])){
            roots.push_back(loopNodes[M].back());
            loopNodes.push_back(vector<int>());
            ++M;
        }
    }

    vector<vector<int> > G(N); // quiénes te dan tazos (en modo árbol)
    for (int i=0; i<N; ++i){
        if (visited[i] == 2) continue;

        int u = i, v = p[i];
        G[v].push_back(u);
    }

    vector<int> subTreeSz(N);
    for (int rt : roots){
        dfsSz(rt, G, subTreeSz);
    }

    vector<int> res(N);
    for (int i=0; i<M; ++i){
        int rt = roots[i];
        int K = loopNodes[i].size();

        int zeroIx, diffTazos;
        map<int,int> tazos;

        dfs(rt, G, subTreeSz, numTazos, res, tazos, zeroIx, diffTazos);

        fenwick_tree LoopPlusRes(K);

        for (auto [numTz, cnt] : tazos){
            int realNum = numTz - zeroIx;
            if (realNum <= 0) continue;

            int forAll = realNum / K;
            LoopPlusRes.updateRange(K-1, forAll*cnt);

            int mod = realNum % K;
            LoopPlusRes.updateRange(mod-1, +cnt);
        }

        for (int j=0; j<K; ++j){
            res[loopNodes[i][j]] += LoopPlusRes.get(j);
        }
    }

    for (int n : res) {
        cout << n << ' ';
    }
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}