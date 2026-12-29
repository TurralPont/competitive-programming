#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 3e18;

void solve(){
    int N; cin >> N;

    vector<int> a;
    a.push_back(-INF);
    for (int i=1; i<=N; ++i){
        int x; cin >> x;
        a.push_back(x);
    }
    a.push_back(INF);

    int l=-INF, r=-INF+1;
    int res=0;
    for (int i=1; i<=N; ++i){
    
        int r1 = a[i]-r, r2 = a[i]-l;
        if (a[i] + r1 >= a[i+1]){
            l = a[i];
            r = a[i+1];
        } else {
            ++res;
            l = a[i]+r1;
            r = min(a[i+1], a[i]+r2);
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