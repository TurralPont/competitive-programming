#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define pi pair<int,int>

const int NUM_BITS=32;

struct binary_trie {
    int N; // num nodes
    vector<int> cnt;
    vector<vector<int> > nxt;

    binary_trie() : N(1), cnt(1,0), nxt(1, vector<int>(2, -1)) {}

    void insert(int x){
        int p=0;
        cnt[0]++;

        for (int j=NUM_BITS; j>=0; --j){
            int msk = (1LL << j);
            int bit = (bool)(x & msk);

            if (nxt[p][bit] == -1){
                nxt[p][bit] = N++;
                cnt.push_back(0);
                nxt.push_back({-1,-1});
            }

            p = nxt[p][bit];
            cnt[p]++;
        }
    }

    // undefined if x isnt on trie
    void remove(int x) { // made for reinsertion shortly after (memory = idc)
        int p=0;
        cnt[0]--;

        for (int j=NUM_BITS; j>=0; --j){
            int msk = (1LL << j);
            int bit = (bool)(x & msk);

            if (nxt[p][bit] == -1){
                return;
            }

            p = nxt[p][bit];
            cnt[p]--;
        }
    }

    int findMxXOR(int x){ // maximize x XOR y for an y in trie
        if (cnt[0] <= 0) return 0;

        int p=0, res=0;
        for (int j=NUM_BITS; j>=0; --j){
            int msk = (1LL << j);
            int bit = (bool)(x & msk);

            int p1 = nxt[p][bit ^ 1];

            if (p1 != -1 && cnt[p1] > 0){
                p = p1;
                res |= msk;
            } else {
                p = nxt[p][bit];
            }
        }

        return res;
    }
};

void dfs(int u, int p, bool ev, vector<vector<pi> > & G, vector<int> & d, vector<bool> & parity){
    parity[u] = ev;

    for (auto [v, w] : G[u]){
        if (v == p) continue;

        d[v] = w ^ d[u];
        dfs(v, u, ev^1, G, d, parity);
    }
}

void solve(){
    int N, Q; cin >> N >> Q;

    vector<vector<pi> > G(N+1);
    for (int i=0; i<N-1; ++i){
        int u, v, w; cin >> u >> v >> w;

        G[u].push_back({v,w});
        G[v].push_back({u,w});
    }

    vector<int> d(N+1);
    d[0] = d[1] = 0;
    vector<bool> parity(N+1);
    dfs(1, 1, false, G, d, parity);

    vector<binary_trie> Tree(2); 
    for (int i=1; i<=N; ++i){
        int x = d[i], md2 = parity[i];
        Tree[md2].insert(x); // 0 -> parity (does not change)
    }

    int yt=0; // y total
    while (Q--){
        char t; cin >> t;

        if (t == '^'){
            int y; cin >> y;
            yt ^= y;
        } else if (t == '?'){
            int v, x; cin >> v >> x;
            int r = d[v]^x, md2 = parity[v];
            Tree[md2].remove(d[v]);

            int op1 = Tree[md2].findMxXOR(r);
            int op2 = Tree[md2^1].findMxXOR(r^yt);

            cout << max(op1,op2) << ' ';

            Tree[md2].insert(d[v]);
        }
    }
    cout << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}