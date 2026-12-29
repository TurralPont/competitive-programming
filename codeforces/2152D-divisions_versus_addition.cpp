#include <iostream>
#include <vector>

using namespace std;

#define int long long

int P(int n){
    if (n == 1) return 0;
    if (n == 2 || n == 3) return 1;

    return P(n/2 + 1) + 1;
}

int R(int n){
    return P(n+1);
}

void solve(){
    int N, Q; cin >> N >> Q;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> sum(N+1,0), cnt(N+1, 0);
    for (int i=0; i<N; ++i){
        int x = a[i];

        sum[i+1] = sum[i] + P(x);
        cnt[i+1] = cnt[i] + R(x) - P(x);
    }

    while (Q--){
        int l, r; cin >> l >> r;
        --l; --r;

        cout << sum[r+1] - sum[l] + (cnt[r+1] - cnt[l]) / 2 << '\n';
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}