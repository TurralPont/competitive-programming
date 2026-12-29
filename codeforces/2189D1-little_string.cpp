#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

const int MOD = 1e9+7;

void solve(){
    int N, C; cin >> N >> C;
    string w; cin >> w;

    if (w[0] == '0' || w[N-1] == '0'){
        cout << "-1\n";
        return;
    }

    int res=1, divs=1; // divs -> f(N) mod C
    for (int i=0; i<N-1; ++i){
        if (w[i] == '0'){
            res = res * i % MOD;
            divs = divs * i % C;
        } else {
            res = res * 2 % MOD;
            divs = divs * 2 % C;
        }
    }

    if (divs != 0){
        cout << res << '\n';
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