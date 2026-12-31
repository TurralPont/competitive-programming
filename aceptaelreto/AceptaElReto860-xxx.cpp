#include <iostream>
#include <string>
#include <deque>

using namespace std;

#define int long long
 
void solve(){
    int res=0;
    string s; cin >> s;
    for (char c : s){
        if (c == 'x'){
            ++res;
        }
    }
    cout << res <<'\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}