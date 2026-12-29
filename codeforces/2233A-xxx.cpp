#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

#define int long long

void solve(){
    float N, X, Y, Z; cin >> N >> X >> Y >> Z;

    float op1 = N/(X+Y);

    float res = max(N - X*Z, (float)0);
    float op2 = Z + res / (X + 10*Y);

    cout << (int)ceil(min(op1, op2)) << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
 
    int T; cin >> T;
    while(T--) solve();
    return 0;
}