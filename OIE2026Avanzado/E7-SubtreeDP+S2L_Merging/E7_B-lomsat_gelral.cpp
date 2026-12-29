#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define int long long

int dfs_sz(int i, int p, vector<vector<int> > & G, vector<int> & subTreeSz){
    int res=1;

    for (int j : G[i]){
        if (j == p) continue;

        res += dfs_sz(j, i, G, subTreeSz);
    }

    return subTreeSz[i] = res;
}

void addCnt(int col, int & sum, int & mxCnt, int times, map<int,int> & cntColors){
    cntColors[col] += times;
    int cnt = cntColors[col];

    if (cnt > mxCnt){
        sum = col;
        mxCnt = cnt;
    } else if (cnt == mxCnt){
        sum += col;
    }
}

int dfs(int i, int p, map<int, int> & cntColors, vector<int> & res, vector<vector<int> > & G, vector<int> & subTreeSz, vector<int> & colors){
    int mxSz=0, mxJ=-1;
    for (int j : G[i]){
        if (j != p && subTreeSz[j] > mxSz){
            mxSz = subTreeSz[j];
            mxJ = j;
        }
    }

    if (mxJ == -1){
        int col = colors[i];
        cntColors[col]++;
        res[i] = col;
        return 1;
    }

    int mxCnt = dfs(mxJ, i, cntColors, res, G, subTreeSz, colors);
    int sum = res[mxJ];

    for (int j : G[i]){
        if (j == p || j == mxJ) continue;

        map<int, int> nwVec;
        dfs(j, i, nwVec, res, G, subTreeSz, colors);

        for (auto [a, b] : nwVec){
            addCnt(a, sum, mxCnt, b, cntColors);
        }
    }

    addCnt(colors[i], sum, mxCnt, 1, cntColors);
    res[i] = sum;
    return mxCnt;
}

void solve(){
    int N; cin >> N;

    vector<int> colors(N);
    for (int & x : colors) cin >> x;

    vector<vector<int> > G(N);
    for (int i=0; i<N-1; ++i){
        int u, v; cin >> u >> v;
        --u; --v;

        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<int> subTreeSz(N); 
    dfs_sz(0, -1, G, subTreeSz);

    map<int, int> cntColors;
    vector<int> res(N);
    dfs(0, -1, cntColors, res, G, subTreeSz, colors);

    for (int n : res) cout << n << ' ';
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}