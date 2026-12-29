#include <iostream>
#include <vector>

using namespace std;

#define int long long

// we search for lower and upper bound 

void solve(){
    int a, b; cin >> a >> b;
    if (b < a) swap(a,b);

    vector<int> us, xs;
    for (int i=2; i<=4; ++i){
        if (b % i == 0){
            us.push_back(b/i);
        }
    }
    
    for (int i=1; i<=2; ++i){
        if (a % i == 0){
            xs.push_back(a/i);
        }
    }
    
    int N = us.size(), M = xs.size();
    for (int i=0; i<N; ++i){
        for (int j=0; j<M; ++j){
          
            int u = us[i], x = xs[j];
            int v = a - u, y = b - x;
            
            if (v > 0 && y > 0 && a % y == 0 && b % v == 0){
                cout << "SI\n";
                return;
            }
        }
    }
    
    cout << "NO\n";
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}