#include <iostream>
#include <vector>
#include <set>

using namespace std;

#define int long long

const int INF = 3e18;

// (M - a) + (M-b)... + (A - M) + (B - M).... =
// = M*szLow - sumLow + sumUp - M*szUp

void solve(){
    int N, K; cin >> N >> K;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    multiset<int> upper, lower;
    int szUp=0, szLow=0;
    int sumUp=0, sumLow=0;
    for (int i=0; i<N; ++i){
        if (i-K >= 0){
            int prev = a[i-K];
            if (lower.count(prev)){
                lower.extract(prev);
                --szLow; sumLow -= prev;
            } else {
                upper.extract(prev);
                --szUp; sumUp -= prev;
            }
        }

        lower.insert(a[i]);
        ++szLow; sumLow += a[i];

        while (szLow+1 > szUp){
            auto it = lower.rbegin();

            ++szUp; sumUp += *it;
            upper.insert(*it); 

            --szLow; sumLow -= *it;
            lower.extract(*it);
        }
        while (szLow < szUp){
            auto it = upper.begin();

            ++szLow; sumLow += *it;
            lower.insert(*it); 

            --szUp; sumUp -= *it;
            upper.extract(*it); 
        }

        if (i >= K-1) {
            int M = *lower.rbegin();
            cout << M*szLow - sumLow + sumUp - M*szUp << ' '; 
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
