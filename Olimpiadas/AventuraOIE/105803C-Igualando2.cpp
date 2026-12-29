#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 3e18;

void solve(){
    int N, K; cin >> N >> K;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    int sum=0;
    for (int x : a) sum += x;

    if (K < N-1){
        cout << ((-sum) % N+N)%N << '\n'; // sum + x = 0 (mod n) <==> x = -sum = -sum + n (mod n)
        return;
    }

    sum = 0;
    vector<int> cnt(N, 0);
    for (int x : a){
        sum += x%N;
        cnt[x % N]++;
    }

    int res = INF, act=0;
    for (int m=N-1; m>=0; --m){
        res = min(res, m * N - sum + N*act);

        act += cnt[m];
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