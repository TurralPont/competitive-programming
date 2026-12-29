#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
    int N; cin >> N;

    if (N == 10){
        cout << "-1\n";
        return;
    }

    int b = N/12;
    int a = N - 12*b;

    if (a == 10){
        --b;
        a+=12;
    }

    if (a + 12*b == N){
        cout << a << ' ' << 12*b << '\n';
    } else {
        cout << "-1\n";
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}