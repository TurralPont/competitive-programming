#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

#define int long long

void dfs(string s, int K, int L, set<string> & res){
    cout << "? " << s << endl;
    int m; cin >> m;
    if (m == -1) exit(0);
    if (m == 0) return;

    string r;
    for (int i=0; i<m; ++i){
        string t; cin >> t;
        res.insert(t);

        if (i == m-1){
            r = t;
        }
    }

    if (m < K){
        return;
    }

    string d = s;
    for (int i=s.size(); i<r.size(); ++i){
        d.push_back(r[i]+1);
        while (d.back() <= 'z'){
            dfs(d, K, L, res);
            d.back()++;
        }
        d.back() = r[i];
    }
    dfs(r, K, L, res);
}

void solve(){
    int K, L; cin >> K >> L;

    set<string> res;
    dfs("", K, L, res);

    cout << "! " << res.size() << endl;
    for (string s : res){
        cout << s << endl;
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}