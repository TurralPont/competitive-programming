#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;
    sort(a.rbegin(), a.rend());

    for (int i=2; i<N; ++i){
        if (a[i] != (a[i-2] % a[i-1])){
            cout << "-1\n";
            return;
        }
    }

    // x,y : x mod y = a[0] AND y mod a[0] = a[1]
    // x,y >= a0
    // suppose x - y = a[0] AND y - a[0] = a[1
    
    cout << a[0] << ' ' << a[1] << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}