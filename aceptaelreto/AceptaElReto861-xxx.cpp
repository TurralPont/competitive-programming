#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool solve(){
    int N; cin >> N;
    if (N == 0) return false;

    vector<int> a(N);
    for (int & x : a) cin >> x;
    
    vector<int> pref(N), suf(N); // included i.e. [0, i]
    pref[0] = a[0]; suf[N-1] = a[N-1];
    for (int i=1; i<N; ++i){
        pref[i] = max(pref[i-1], a[i]);
    }
    for (int i=N-2; i>=0; --i){
        suf[i] = max(suf[i+1], a[i]);
    }

    int res=0;
    for (int i=0; i<N; ++i){
        int l=0,r=0;
        if (i-2 >= 0){
            l = pref[i-2];
        }
        if (i+2 < N){
            r = suf[i+2];
        }

        if (l == 0 && r==0) continue;

        res = max(res, a[i] + max(l,r));
    }
    
    cout << res << '\n';
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while (solve());
    return 0;
}