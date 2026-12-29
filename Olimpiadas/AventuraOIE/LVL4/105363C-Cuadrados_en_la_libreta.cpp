#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
    int M, N; cin >> M >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> prefixSum(N+1); prefixSum[0] = 0;
    for (int i=1; i<=N; ++i){
        prefixSum[i] = prefixSum[i-1] + a[i-1];
    }

    // cuadrado (x, a_i) -> a_i-x+1 <= M -> res += M - (a_i-x+1) +1 = M + x - a_i
    int res=0;
    int l=0;
    for (int r=1; r<N; ++r){
        while (l < r && a[r]-a[l]+1 > M){
            ++l;
        }
        if (l == r) continue;

        int d = r-l; // cuantos x hay

        res += d*(M - a[r]) + prefixSum[r] - prefixSum[l];
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}