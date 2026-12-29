#include <iostream>
#include <vector>
#include <math.h>

using namespace std;

#define int long long

void solve(){
    int N, Q; cin >> N >> Q;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    int sq = sqrt(N/2)+1;
    vector<int> bl(2*sq+1, 0);
    for (int i=0; i<N; ++i){
        bl[i / sq] += a[i];
    }

    while (Q--){
        int t; cin >> t;

        if (t == 1){
            int pos, val; cin >> pos >> val;
            --pos;

            int dif = val - a[pos];
            a[pos] = val;
            bl[pos / sq] += dif;
        } else if (t == 2){
            int l, r; cin >> l >> r;
            --l; --r;

            int res = 0;
            while (l <= r && l % sq != 0){
                res += a[l];
                ++l;
            }
            while (l+sq-1 <=r){
                res += bl[l/sq];
                l += sq;
            }
            while (l <= r){
                res += a[l];
                ++l;
            }

            cout << res << '\n';
        }
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}