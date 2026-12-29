#pragma GCC optimize("O3")
#include <iostream>
#include <vector>

using namespace std;

#define ll long long

struct Trie {
    int N;
    vector<vector<int> > G, subPos;

    Trie (int sz) : N(1), G(sz, vector<int>(2,-1)), subPos(sz) {}

    void insert(int num, int ix){
        int v=0;

        subPos[0].push_back(ix);

        for (int j=29; j>=0; --j){
            int x = (bool)(num & (1 << j));

            if (G[v][x] == -1){
                G[v][x] = N;
                v = N++;
            } else {
                v = G[v][x];
            }

            subPos[v].push_back(ix);
        }
    }

    void get(int v, int b, vector<vector<ll> > & invs){
        int u0 = G[v][0], u1 = G[v][1];

        if (u0 == -1 && u1 != -1){
            get(u1, b-1, invs);
        } else if (u1 == -1 && u0 != -1){
            get(u0, b-1, invs);
        }

        if (u0 == -1 || u1 == -1){
            return;
        }

        get(u0, b-1, invs);
        get(u1, b-1, invs);

        int M0 = subPos[u0].size(), M1 = subPos[u1].size();

        ll sum0=0, sum1=0; // invs with the bit = 0
        int ix0=0, ix1=0;
        while (ix0 < M0){
            while (ix1 < M1 && subPos[u1][ix1] < subPos[u0][ix0]){
                ++ix1;
            }

            sum0 += ix1;
            sum1 += M1 - ix1;
            ++ix0;
        }

        invs[b][0] += sum0;
        invs[b][1] += sum1;
    }
};

const int MAX_N=5e6+100;

void solve(){
    int N; cin >> N;

    Trie Nums(MAX_N);
    for (int i=0; i<N; ++i){
        int x; cin >> x;
        Nums.insert(x, i);
    }

    vector<vector<ll> > invs(30, vector<ll>(2,0));
    Nums.get(0, 29, invs);

    ll res=0;
    int x=0;
    for (int j=0; j<=29; ++j){
        if (invs[j][1] < invs[j][0]){
            x |= (1 << j);
            res += invs[j][1];
        } else {
            res += invs[j][0];
        }
    }

    cout << res << ' ' << x << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}