#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

#define int long long

const int caseTwo[8] = {1,2,1,1,2,2,1,2};

void solve(){
    int N; cin >> N;

    int p=0;
    if (N % 2 == 1){
        cout << "1 1 2 1 2 3 1 3 2 2 3 3 ";
        N -= 3;
        p=3;
    }

    for (int i=0; i<N; i+=2){
        for (int j=0; j<8; ++j){
            cout << caseTwo[j]+i+p << ' ';
        }
    }
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}