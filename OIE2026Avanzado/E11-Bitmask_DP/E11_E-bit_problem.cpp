#include <iostream>
#include <vector>

using namespace std;

const int M = 21;
const int pt = (1<<M);

int neg(int n){
    return (pt-1) ^ n;
}

void solve(){
    int N; cin >> N;

    vector<int> cnt(pt, 0), invCnt(pt, 0);
    vector<int> a(N);
    for (int i=0; i<N; ++i){
        int x; cin >> x;
        a[i] = x;
        cnt[x]++;
        invCnt[neg(x)]++;
    }

    vector<int> dp1 = cnt, dp2 = invCnt;
    for (int i=0; i<M; ++i){
        for (int m=0; m<pt; ++m){
            if (m & (1 << i)){
                dp1[m] += dp1[m ^ (1 << i)];
                dp2[m] += dp2[m ^ (1 << i)];
            }
        }
    }

    for (int n : a){
        cout << dp1[n] << ' ' << dp2[neg(n)] << ' ' << N - dp1[neg(n)] << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}