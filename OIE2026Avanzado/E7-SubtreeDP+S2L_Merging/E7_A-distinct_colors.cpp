#include <iostream>
#include <vector>
#include <set>

using namespace std;

int dfs_sz(int i, int p, vector<vector<int> > & G, vector<int> & subTreeSz){
    int res=1;

    for (int j : G[i]){
        if (j == p) continue;

        res += dfs_sz(j, i, G, subTreeSz);
    }

    return subTreeSz[i] = res;
}

void dfs(int i, int p, set<int> & pathColors, vector<int> & res, vector<vector<int> > & G, vector<int> & subTreeSz, vector<int> & colors){
    int mxSz=0, mxJ=-1;
    for (int j : G[i]){
        if (j != p && subTreeSz[j] > mxSz){
            mxSz = subTreeSz[j];
            mxJ = j;
        }
    }

    if (mxJ == -1){
        pathColors.insert(colors[i]);
        res[i] = 1;
        return;
    }

    dfs(mxJ, i, pathColors, res, G, subTreeSz, colors);

    for (int j : G[i]){
        if (j == p || j == mxJ) continue;

        set<int> nwSet;
        dfs(j, i, nwSet, res, G, subTreeSz, colors);

        for (int c : nwSet){
            pathColors.insert(c);
        }
    }

    pathColors.insert(colors[i]);
    res[i] = pathColors.size();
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

    set<int> totalColors;
    vector<int> res(N);
    dfs(0, -1, totalColors, res, G, subTreeSz, colors);

    for (int n : res) cout << n << ' ';
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}