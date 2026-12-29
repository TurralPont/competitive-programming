#include <iostream>
#include <vector>
#include <algorithm>
#include <math.h>

using namespace std;

#define int long long

const int MAX_XOR = (1 << 20) + 5;

struct Query {
    int l, r, S, ix;
    int bl;

    Query() {}
    Query(int l_, int r_, int S_, int ix_) : l(l_), r(r_), S(S_), ix(ix_) {
        bl = l / S;
    }
};

bool operator<(Query a, Query b){
    return a.bl < b.bl  || (a.bl == b.bl && (a.r < b.r));
}

void solve(){
    int N, M, K; cin >> N >> M >> K;

    int S = sqrt(N);

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<Query> queries(M);
    for (int i=0; i<M; ++i){
        int l, r; cin >> l >> r;
        --l; --r;

        queries[i] = Query(l, r, S, i);
    }
    sort(queries.begin(), queries.end());

    vector<int> prefXOR(N+1);
    prefXOR[0] = 0;
    for (int i=1; i<=N; ++i){
        prefXOR[i] = prefXOR[i-1] ^ a[i-1];
    }

    vector<int> resQuery(M);
    int l=0, r=-1;
    int ans=0;
    vector<int> cnt(MAX_XOR+1, 0);
    cnt[0] = 1;

    for (int i=0; i<M; ++i){
        int ql = queries[i].l, qr = queries[i].r, ix = queries[i].ix;

        while (r < qr){
            int num = prefXOR[++r + 1];
            
            int obj = K ^ num; // num ^ obj = K <==> obj = K ^ num
            ans += cnt[obj];

            cnt[num]++;
        }
        while (r > qr){
            int num = prefXOR[r-- + 1];
            cnt[num]--;

            int obj = K ^ num;
            ans -= cnt[obj];
        }

        while (l > ql){
            int num = prefXOR[--l];
            
            int obj = K ^ num; // obj ^ num = K <==> obj = K ^ num
            ans += cnt[obj];

            cnt[num]++;
        }
        while (l < ql){
            int num = prefXOR[l++];
            cnt[num]--;

            int obj = K ^ num;
            ans -= cnt[obj];

        }

        resQuery[ix] = ans;
    }

    for (int n : resQuery) cout << n << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}