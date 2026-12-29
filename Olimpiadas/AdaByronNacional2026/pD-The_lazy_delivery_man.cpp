#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
    int N; cin >> N;

    vector<int> a(N+2);
    a[0] = a[N+1] = 0;
    for (int i=1; i<=N; ++i) cin >> a[i];

    int total=0;
    for (int i=0; i<=N; ++i){
        total += abs(a[i] - a[i+1]);
    }
    
    int res = total;
    for (int i=1; i<=N; ++i){
        int delta = + abs(a[i-1]-a[i+1]) - abs(a[i-1] - a[i]) - abs(a[i] - a[i+1]);
        
        res = min(res, total + delta);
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