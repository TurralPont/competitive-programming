#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
    int N; cin >> N;
    
    vector<int> a(N), b(N);
    for (int & x : a) cin >> x;
    for (int & x : b) cin >> x;

    vector<int> dp(N+1, 0);
    int sum=0, res = 0;
    for (int i=0; i<N; ++i){
        int x = a[i], y = b[i];

        if (x == y){
            dp[x] += dp[x-1];
            dp[x-1] = 0;

            if (x == 1){ // [i,i]
                dp[1]++;
            } else {
                dp[0]++;
            }
            ++sum;
        } else {
            sum -= dp[x-1];
            dp[x-1] = 0;

            sum -= dp[y-1];
            dp[y-1] = 0;

            if (x > 1 && y > 1){
                ++sum;
                dp[0]++;
            }
        }

        res += sum;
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