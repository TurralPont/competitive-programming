#include <iostream>
#include <vector>

using namespace std;

#define int long long

bool check(int x, int p, int imp){
    if (x < imp || (x-imp) & 1) return false;

    int k = (x - imp)/2;

    return (p >= k) && ((p-k) % x == 0);
}

void solve(){
    int N; cin >> N;

    int imp=0, sum=0;
    int pairs=0;
    for (int i=0; i<N; ++i){
        int x; cin >> x;

        sum += x;
        if (x & 1) ++imp;

        pairs += x/2;
    }

    if (imp <= 1){
        cout << "1\n";
        return;
    }

    // mid = imp + 2k
    // left = pairs - k
    // x | left

    int mn=sum;
    for (int i=1; i*i <= sum; ++i){
        if (sum % i != 0) continue;
        
        if (check(i, pairs, imp)){
            mn = min(mn, i);
        }

        if (check(sum/i, pairs, imp)){
            mn = min(mn, sum/i);
        }
    }

    cout << mn << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}