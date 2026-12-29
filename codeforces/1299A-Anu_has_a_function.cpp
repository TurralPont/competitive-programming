#include <iostream>
#include <vector>

using namespace std;

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> cnt(32, 0);
    for (int i=0; i<N; ++i){
        for (int j=0; j<32; ++j){
            int p = (1 << j);
            
            cnt[j] += ((a[i] & p) > 0);
        }
    }

    int mask=0;
    for (int j=0; j<32; ++j){
        int p = (1 << j);
        if (cnt[j] == 1){
            mask |= p;
        }
    }

    int ix=0, mxVal=0;
    for (int i=0; i<N; ++i){
        int val = a[i] & mask;
        
        if (val > mxVal){
            mxVal = val;
            ix = i;
        }
    }

    cout << a[ix];
    for (int i=0; i<N; ++i){
        if (ix == i) continue;

        cout << ' ' << a[i];
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}