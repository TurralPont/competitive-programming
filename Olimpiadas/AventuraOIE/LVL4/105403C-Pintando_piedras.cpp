#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9+7;

int mod(int n){
    return (n % MOD + MOD) % MOD;
}

void solve(){
    int N, C; cin >> N >> C;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    if (C==1){
        cout << (N == 1) << '\n';
        return;
    }

    for (int i=0; i+1<N; ++i){
        if (a[i] != 0 && a[i] == a[i+1]){
            cout << "0\n";
            return;
        }
    }

    vector<int> f(N+1), g(N+1), h(N+1);

    h[0] = 1;
    for (int i=1; i<=N; ++i){
        h[i] = (h[i-1] * (C-1)) % MOD;
    }

    f[1] = C-1;
    g[1] = C-2;
    for (int i=2; i<=N; ++i){
        f[i] = mod(h[i] - f[i-1]);
        g[i] = mod(h[i] - g[i-1]);
    }

    int res=1;
    int ix=0;
    while (ix < N){
        while (ix < N && a[ix] != 0) ++ix;
        if (ix >= N) break;

        int x0 = (ix == 0 ? -1 : a[ix-1]);
        int act=0;
        while (ix < N && a[ix] == 0) {
            ++act;
            ++ix;
        }
        int x1 = (ix == N ? -1 : a[ix]);

        if (x0 == -1 && x1 == -1){
            res = res*C % MOD *h[N-1] % MOD;
        } else if (x0 == -1 || x1 == -1){
            res = res*h[act] % MOD;
        } else if (x0 == x1){
            res = res*f[act] % MOD;
        } else if (x0 != x1){
            res = res*g[act] % MOD;
        }
    }

    cout << res % MOD << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}