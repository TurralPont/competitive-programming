#include <iostream>
#include <vector>

using namespace std;

#define int long long

int C(int n, int k){
    if (n == k || k==0) return 1;

    return C(n-1,k-1)*n/k;
}

void solve(){
    int N, K; cin >> N >> K;

    if (K > N/2) K = N-K;

    cout << C(N,K) << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}