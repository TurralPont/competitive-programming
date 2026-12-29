#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9+7;

void solve(){
    int N, K; cin >> N >> K;

    if (K==0){
        cout << "1\n";
        return;
    }

    vector<int> dp(N+1,0); // longitud i acabando en apagada
    dp[0] = 1;
    
    int sum=0; // [i-K-1, i-1]
    for (int i=1; i<=N; ++i){
        sum = (sum+dp[i-1])%MOD;

        int j = i-K-2;
        if (j >= 0){
            sum = (sum-dp[j]+MOD)%MOD;
        }

        dp[i] = sum;
    }

    int res=0;
    if (K==N){ // all on apart
        ++res;
        --K;
    }

    for (int l=0; l<=K; ++l) { // longitud en la conexion (on)
        res += (l+1)*dp[N-l-1]%MOD;
        res %= MOD;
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