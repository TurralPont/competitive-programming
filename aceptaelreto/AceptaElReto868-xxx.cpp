#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXA = 51;

bool solve(){
    int N; cin >> N;
    if (N == 0) return false;

    vector<unsigned char> a(N);
    for (auto & x : a){
        int v; cin >> v;
        x = v;
    }

    vector<int> dp(MAXA);
    for (int i=N-1; i>=0; --i){
        if (a[i] == 0){
            dp[i%MAXA] = dp[(i+1)%MAXA];
            continue;
        }

        int j = min(i+a[i],N);
        dp[i%MAXA] = max(dp[(i+1)%MAXA], dp[j%MAXA]+a[i]);
    }
    
    cout << dp[0] << '\n';
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while (solve());
    return 0;
}