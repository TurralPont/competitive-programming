#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

void solve(){
    int K; cin >> K;

    string wins; cin >> wins;
    int N = wins.size();

    wins.push_back('-');
    reverse(wins.begin(), wins.end());

    vector<int> dp(N+1);
    for (int i=N; i>=1; --i){
        int l = 2*i, r=2*i+1;

        if (l > N){
            dp[i] = (wins[i] == '?' ? 2 : 1);
        } else if (wins[i] == '1'){
            dp[i] = dp[l];
        } else if (wins[i] == '0'){
            dp[i] = dp[r];
        } else {
            dp[i] = dp[r] + dp[l];
        }
    }

    int Q; cin >> Q;
    while (Q--) {
        int p; char c;
        cin >> p >> c;
        
        p = N - p + 1;
        wins[p] = c;

        while (p >= 1){
            int l = 2*p, r=2*p+1;

            if (l > N){
                dp[p] = (wins[p] == '?' ? 2 : 1);
            } else if (wins[p] == '1'){
                dp[p] = dp[l];
            } else if (wins[p] == '0'){
                dp[p] = dp[r];
            } else {
                dp[p] = dp[r] + dp[l];
            }

            p /= 2;
        }

        cout << dp[1] << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}