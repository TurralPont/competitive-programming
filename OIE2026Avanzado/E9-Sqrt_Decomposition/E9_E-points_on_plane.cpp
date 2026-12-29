#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <math.h>

using namespace std;

#define int long long

struct Query {
    int l, r, ix, S;

    Query() {}
    Query(int _l, int _r, int _ix, int _S) : l(_l), r(_r), ix(_ix), S(_S) {}
};

bool operator<(const Query &a, const Query &b){
    return a.l / a.S < b.l / b.S || (a.l / a.S == b.l / b.S && a.r < b.r);
}

void solve(){
    int N=1e6, Q; cin >> Q;

    int S = sqrt(N); // bucket/block size

    // we go up through points in [S*(i+1), S*(i+1)) then down to next block
    // height and width = S
    // block travel = h * w = S^2
    // go down = N/S
    // num block = N/S

    // T(N) = N/S * (S^2 + N/S)
    // d T(N) / dS = - N^2/S^2 + N  = 0 <==> S^2 = N <==> S = sqrt(N)

    vector<Query> queries;
    for (int i=0; i<Q; ++i){
        int l, r; cin >> l >> r;
        --l; --r;

        queries.push_back(Query(l, r, i, S));
    }
    sort(queries.begin(), queries.end());

    for (Query q : queries){
        cout << q.ix+1 << ' ';
    }
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}