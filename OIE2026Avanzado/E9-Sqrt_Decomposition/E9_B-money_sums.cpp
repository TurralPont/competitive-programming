#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

#define int long long

const int INF = 3e18;
const int MAX_SUM = 100 * 1000 + 1;

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    bitset<MAX_SUM> dp(1);
    for (int i=0; i<N; ++i){
        int num = a[i];
        dp |= (dp << num);
    }

    cout << dp.count() - 1 << '\n';
    for (int i=1; i<MAX_SUM; ++i){
        if (dp.test(i)){
            cout << i << ' ';
        }
    }
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}
