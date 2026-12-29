#include <iostream>
#include <vector>
#include <string> 
#include <map>

using namespace std;

#define int long long

void solve(){
    int N, M; cin >> N >> M;
 
    map<int, int> blocked;
    for (int i=0; i<M; ++i){
        int r, c; cin >> r >> c;

        if (blocked.count(c)){
            blocked[c] = -1;
        } else {
            blocked[c] = r;
        }
    }

    int ix=1, state=0; // 0 -> nothing, 1 -> top, 2 -> bottom
    for (auto [c, r] : blocked){
        if (r == -1){
            if (state != 0){
                cout << "NO\n";
                return;
            }
            ix = c+1;
            continue;
        } 

        int d = c - ix; 
        if (d % 2 == 1 && state != 0){
            state = 3 - state;
        }

        if (state == 0){
            ix = c+1;
            state = 3-r;
        } else if (r == -1 || r == state){
            cout << "NO\n";
            return;
        } else {
            ix = c+1;
            state = 0;
        }
    }

    cout << (state == 0 ? "YES\n" : "NO\n");
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}