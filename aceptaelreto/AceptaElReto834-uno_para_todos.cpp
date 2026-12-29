#include <iostream>
#include <vector>

using namespace std;

#define int long long

int neg(int x){
    for (int i=0; i<10; ++i){
        x ^= (1 << i);
    }
    return x;
}

int getMask(int x){
    int res=0;

    while(x > 0){
        res |= (1 << (x%10));
        x/=10;
    }

    return res;
}

void solve(){
    int N; cin >> N;
    int pot = (1<<10);

    vector<int> cnt(pot, 0);
    for (int i=0; i<N; ++i) {
        int x; cin >> x;
        int bt = getMask(x);
        cnt[bt]++;
    }
    
    int notPairs = 0;
    for (int i=1; i<pot; ++i){
        int x = neg(i); // damn that negative bit
        for (int j=x; j>0; j = (j-1)&x){
            if (j > pot) continue;
            // j sub ~i -> j, i -> not pairs
            notPairs += cnt[i]*cnt[j];
        }
    }

    cout << (N*(N-1) - notPairs)/2 << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}