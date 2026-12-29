#include <iostream>
#include <vector>
#include <set>

using namespace std;

const int MAX_N = 1e5+1;

void solve(){
    int N, X; cin >> N >> X;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> b;
    for (int x : a) {
        if (x != 1 && X % x == 0){
            b.push_back(x);
        }
    }

    if (b.empty()){
        cout << "1\n";
        return;
    }

    set<int> divs; divs.insert(X);
    int res=1;
    for (int x : b){
        if (divs.count(x)){
            ++res;
            divs.clear();
            divs.insert(X);
        }

        for (int d : divs){
            if (d % x == 0){
                divs.insert(d / x);
            }
        }
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}