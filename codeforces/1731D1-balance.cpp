#include <iostream>
#include <map>

using namespace std;

#define int long long

void solve(){
    int Q; cin >> Q;
    
    map<int, int> posK, cnt; 
    while (Q--){
        char c; cin >> c;

        if (c == '+'){
            int x; cin >> x;
            cnt[x] = 1;
        } else {
            int k; cin >> k;
            int ix=max(1LL, posK[k]);

            while (cnt.count(k*ix)){
                ++ix;
            }
            posK[k] = ix;

            cout << k*ix << '\n';
        }
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}   