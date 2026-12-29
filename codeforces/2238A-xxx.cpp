#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

const int INF = 1e9;

void solve(){
    int N, C; cin >> N >> C;

    vector<int> a(N), b(N);
    for (int & x : a) cin >> x;
    for (int & x : b) cin >> x;
    

    int op1=0;
    for (int i=0; i<N; ++i){
        if (a[i] >= b[i]){
            op1 += a[i] - b[i];
        } else {
            op1 = INF;
            break;
        }
    }

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    
    int op2=C;
    for (int i=0; i<N; ++i){
        if (a[i] >= b[i]){
            op2 += a[i] - b[i];
        } else {
            op2 = INF;
            break;
        }
    }

    int res = min(op1, op2);
    cout << (res == INF ? -1 : res) << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}   