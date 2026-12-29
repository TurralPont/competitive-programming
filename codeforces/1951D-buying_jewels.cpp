#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 3e18;

void solve(){
    int N, K; cin >> N >> K;

    if (N < K || (N <= 2*K-2 && N > K)) {
        cout << "NO\n";
    } else if (N == K){
        cout << "YES\n1\n1\n";
    } else if (K == 1){
        cout << "YES\n1\n";
        cout << N << '\n';
    } else {
        cout << "YES\n2\n";
        cout << N - K + 1 << ' ' << 1 << '\n';
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    int T; cin >> T;
    while(T--) solve();
    return 0;
}