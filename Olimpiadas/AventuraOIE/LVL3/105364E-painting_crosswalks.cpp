#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

bool isPossible(int m, int N, int K, vector<pi> & a){
    int act=0;
    int ix=0;

    while (ix < N && K >= 0){
        if (a[ix].first + a[ix].second - 1 <= act) {
            ++ix;
            continue;
        }

        int ai, li;
        if (act+1 > a[ix].first){
            ai = act+1;
            li = a[ix].first+a[ix].second - ai;
        } else {
            ai = a[ix].first;
            li = a[ix].second;
        }

        int need= (li + m - 1) / m; // a + m*n > a + l <==> n = ceil(l/m)
        K -= need;
        act = ai + m*need - 1;
        ++ix;
    }

    return K >= 0;
}

void solve(){
    int N, K; cin >> N >> K;

    vector<pi> a(N);
    for (int i=0; i<N; ++i){
        cin >> a[i].first >> a[i].second;
    }
    sort(a.begin(), a.end());

    int l=0, r=INF, mid;
    while (l+1 < r){
        mid = (l+r)/2;

        if (isPossible(mid, N, K, a)){
            r = mid;
        } else {
            l = mid;
        }
    }

    cout << r << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}