#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9+7;

void solve(){
    int N; cin >> N;

    vector<int> pos(N);
    for (int i=0; i<N; ++i){
        int x; cin >> x;
        pos[x] = i;
    }

    int res=1;
    int l=pos[0], r=pos[0];
    int d=0;
    for (int i=1; i<N; ++i){
        int np = pos[i];

        if (l < np && np < r){
            res = res*d % MOD;
            --d;
        } else if (np < l) {
            d += l-np-1;
            l = np;
        } else if (np > r){
            d += np-r-1;
            r = np;
        }
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}