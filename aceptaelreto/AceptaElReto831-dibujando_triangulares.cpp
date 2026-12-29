#include <iostream>
#include <vector>

using namespace std;

#define int long long

int digs(int n){
    int res=0;
    while(n > 0){
        ++res;
        n /= 10;
    }
    return res;
}

void solve(){
    int N; cin >> N;

    int l = N*(N-1)/2+1, r = N*(N+1)/2;

    int res = N-1;
    for (int i=l; i<=r; ++i){
        res += digs(i);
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