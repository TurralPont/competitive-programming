#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

const int INF = 2e9;

int getMaxDefeat(int N, int M, int R, vector<int> & a, vector<int> & h){ // R = number of attacks we will make
    vector<int> open, close;

    for (int i=0; i<N; ++i){
        // d -> distance of p
        // h_i - r * (m - d) <= 0 <==> h_i - rm + rd <= 0 <==> rd <= rm - h_i <==> d <= (rm - h_i) / r
        
        if (h[i] > R*M) continue;
        int d = (R*M - h[i])/R;

        int l = a[i] - d; // a_i - l = d <==> l = a_i - d
        int r = a[i] + d; // r - a_i = d <==> r = a_i + d

        open.push_back(l);
        close.push_back(r);
    }
    
    sort(open.begin(), open.end());
    sort(close.begin(), close.end());

    N = open.size();

    int ix1=0, ix2=0;
    int res=0, act=0;
    while (ix1 < N){
        while (ix2 < N && close[ix2] < open[ix1]){
            ++ix2;
            --act;
        }

        act++;
        res = max(res, act);
        ++ix1;
    }

    return res;
}

void solve(){
    int N, M, K; cin >> N >> M >> K;

    vector<int> a(N), h(N);
    for (int & x : h) cin >> x;
    for (int & x : a) cin >> x;

    int l=0, r=INF, mid; // l no r si
    while (l+1 < r){
        mid = (l+r)/2;

        if (getMaxDefeat(N, M, mid, a, h) < K){
            l = mid;
        } else {
            r = mid;
        }
    }

    cout << (r == INF ? -1 : r) << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}