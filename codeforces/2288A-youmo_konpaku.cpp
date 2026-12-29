#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

#define int long long

void solve(){
    int N; cin >> N; 

    if (N==1){
        cout << "1\n";
        return;
    }

    int j=1, sum=1;
    int res=N+1;
    for (int i=2; i<=N+1; ++i){ // charges
        sum += i;
        while (j <= i && sum-j >= N){
            sum -= j;
            ++j;
        }

        if (sum >= N) res = min(res, (i-1) + (i-j+1));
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