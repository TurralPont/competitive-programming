#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9 + 7;

int getZero(int n){
    return n/3;
}

int getOne(int n){
    return (n+2)/3;
}   

int getTwo(int n){
    return (n+1)/3;
}

void solve(){
    int N, l, r; cin >> N >> l >> r;

    int cnt[3];
    for (int i=0; i<3; ++i){
        cnt[i] = (r + (3 - i)%3)/3 % MOD - ((l-1) + (3 - i)%3)/3 % MOD;
    }

    vector<int> dp = {cnt[0],cnt[1],cnt[2]};
    vector<int> nxtDp = {0,0,0};
    for (int i=1; i<N; ++i){
        for (int i=0; i<3; ++i){
            for (int j=0; j<3; ++j){
                int nw = (i+j)%3;
                nxtDp[nw] += dp[i]*cnt[j] % MOD;
                nxtDp[nw] %= MOD;
            }
        }

        dp = nxtDp;
        nxtDp = {0,0,0};
    }

    cout << dp[0] % MOD << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}