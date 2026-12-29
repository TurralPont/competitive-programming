#include <iostream>
#include <vector>

using namespace std;

#define pi pair<int,int>

pi dfs(int i, int p, int & mxD, int &l, int &r, int &lca, vector<int> & deep, vector<int> & par, vector<vector<int> > & G){
    deep[i] = deep[p]+1;
    par[i] = p;

    pi fr={0,i}, sc={0,i};
    for (int j : G[i]){
        if (j == p) continue;

        pi son = dfs(j, i, mxD, l, r, lca, deep, par, G);

        if (son >= fr){
            sc = fr;
            fr = son;
        } else if (son > sc){
            sc = son;
        }
    }

    int nwD = fr.first+sc.first+1;
    if (nwD > mxD){
        mxD = nwD;
        l = fr.second;
        r = sc.second;
        lca = i;
    }

    return {fr.first+1, fr.second};
}

void solve(){
    int N; cin >> N;

    vector<vector<int> > G(N+1);
    for (int i=0; i<N-1; ++i){
        int u, v; cin >> u >> v;

        G[u].push_back(v);
        G[v].push_back(u);
    }

    vector<int> deep(N+1, -1), par(N+1, 1);
    int mxD=0, l, r, lca;
    dfs(1, 1, mxD, l, r, lca, deep, par, G);

    int res = (mxD+1)/2 + (mxD%4 == 2);
    cout << res << '\n';

    int dl = deep[l]-deep[lca], dr=deep[r]-deep[lca];
    if (dr > dl) swap(l,r);

    int mid = l;
    for (int i=0; i<(mxD-1)/2; ++i){
        mid = par[mid];
    }

    if (mxD%2 == 1){
        for (int i=0; i<res; ++i){
            cout << mid << ' ' << i << '\n';
        }
    } else { // 1 2 3 4 5 6
        for (int i=0; i<res/2; ++i){
            cout << mid << ' ' << 2*i+1 << '\n';
            cout << par[mid] << ' ' << 2*i+1 << '\n';
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}