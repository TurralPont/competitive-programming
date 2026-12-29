#include <iostream>
#include <vector>
#include <set>

using namespace std;

#define int long long

const int INF = 3e18;

void solve(){
    int N, K; cin >> N >> K;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    multiset<int> upper, lower;
    int szUp=0, szLow=0;
    for (int i=0; i<N; ++i){
        if (i-K >= 0){
            int prev = a[i-K];
            if (lower.count(prev)){
                lower.extract(prev);
                --szLow;
            } else {
                upper.extract(prev);
                --szUp;
            }
        }

        lower.insert(a[i]); ++szLow;
        while (szLow+1 > szUp){
            auto it = lower.rbegin();
            upper.insert(*it); ++szUp;
            lower.extract(*it); --szLow;
        }
        while (szLow < szUp){
            auto it = upper.begin();
            lower.insert(*it); ++szLow;
            upper.extract(*it); --szUp;
        }

        if (i >= K-1) cout << *lower.rbegin() << ' ';
    }
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}
