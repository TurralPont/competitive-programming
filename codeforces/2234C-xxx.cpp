#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
    int N; cin >> N;

    vector<int> h(N);
    for (int & x : h) cin >> x;

    vector<int> hp(N);
    for (int i=0; i<N; ++i){
        hp[i] = h[(i-1+N)%N];
    }

    for (int i=0; i<N; ++i){
        vector<int> w(N,-1);
        w[i] = 0;

        int l=(i-1+N)%N, r=(i+1)%N;
        while ((l+1)%N  != r){
            if (h[l] <= hp[r]){
                int m = h[l];

                while ((l+1)%N != r && h[l] <= m){
                    w[l] = m;
                    l = (l-1+N)%N;
                }
            } else {
                int m = hp[r];

                while ((r-1+N)%N != l && hp[r] <= m){
                    w[r] = m;
                    r = (r+1)%N;
                }  
            }
        }

        int res=0; 
        for (int x : w) res += x;
        cout << res << ' ';
    }
    cout << '\n';
}

signed main(){

    int T; cin >> T;
    while(T--) solve();
    return 0;
}