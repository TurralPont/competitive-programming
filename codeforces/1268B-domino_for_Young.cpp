#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    int res=0;
    for (int x : a) res += x;

    int d=0;
    for (int i=0; i<N; ++i){
        if (a[i]%2 == 1){
            d += (i%2 == 0 ? +1 : -1);
        }
    }

    cout << (res-abs(d))/2 << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}