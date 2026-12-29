#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9+7;
const int MAX = 50000;

int f[MAX+1];
int g[MAX+1];

void solve(){
    int N; cin >> N;

    cout << f[N] % MOD << '\n'; // its just a power but im too lazy
}

void init(){
    f[1] = 0;
    f[2] = 90;
    
    g[1] = 10;
    g[2] = 10;
    
    for (int x=3; x<=MAX; ++x){
        g[x] = 10 * g[x-2] % MOD;
        f[x] = ((10 * f[x-2] % MOD) + (10 * 9 * g[x-2] % MOD)) % MOD;
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    init();

    int T; cin >> T;
    while(T--) solve();
    return 0;
}