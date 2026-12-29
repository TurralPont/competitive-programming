#include <iostream>
#include <vector>

using namespace std;

// 03:23,01

void solve(){
    int N, T; cin >> N >> T;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    int r=0, sum=0;
    int res=0;
    for (int l=0; l<N; ++l){
        while (r < N && sum+a[r] <= T){
            sum += a[r];
            ++r;
        }

        res = max(res, r-l);
        sum -= a[l];
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}