#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
    int N, M, K; cin >> N >> M >> K;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> d(M), f(K);
    for (int & x : d) cin >> x;
    for (int & x : f) cin >> x;
    sort(d.begin(), d.end());
    sort(f.begin(), f.end());

    int mx=0, sc=0;
    int ix=0;
    for (int i=0; i+1<N; ++i){
        int da = a[i+1]-a[i];

        if (da >= mx){
            sc = mx;
            mx = da;
            ix=i;
        } else if (da > sc){
            sc = da;
        }
    }

    int j=K-1;
    int obj = (a[ix+1]+a[ix])/2;
    int res=mx;
    for (int i=0; i<M; ++i){
        int sum = d[i]+f[j];
        while (j > 0 && sum > obj){
            if (a[ix] <= sum && sum <= a[ix+1]){
                res = min(res, max(sum-a[ix], a[ix+1]-sum));
            }
            
            --j;
            sum = d[i]+f[j];
        }
        if (a[ix] <= sum && sum <= a[ix+1]){
            res = min(res, max(sum-a[ix], a[ix+1]-sum));
        }
    }
    res = max(res, sc);

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}