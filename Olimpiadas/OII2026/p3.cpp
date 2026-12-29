#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
    int N, K; cin >> N >> K;

    vector<int> H(N);
    for (int & x : H) cin >> x;

    int res=0;
    int l=0;
    while(l < N && H[l] == 0){
        ++l;
    }
    int r = N-1;
    while (r >= 0 && H[r] == 0){
        --r;
    }
    if (r < l) {
        cout << "0\n";
        return;
    }

    int C = H[l];

    int ix = l;
    while (ix < r){
        while (ix < r && H[ix] > 0) ++ix;

        if (ix == r) break;

        int len=0;
        while (ix < r && H[ix] == 0) {
            ++ix;
            ++len;
        }
        res += max(0LL, C*len - (len+1)/2);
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