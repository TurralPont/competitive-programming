#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define int long long

bool good(int num){
    return __builtin_clzll(1)+1 ==  __builtin_clzll(num) + __builtin_ctzll(num) + __builtin_popcountll(num);
}

int getGive(int num){
    return __builtin_ctzll(num)+1; // 001100 = 2^5 - 2^3 -> 3
}

int getGet(int num){
    return __builtin_popcountll(num) + __builtin_ctzll(num) + 1;
}

void solve(){
    int N; cin >> N;
    
    vector<int> a(N);
    for (int & x : a) cin >> x;

    int sum=0;
    for (int n : a) sum += n;

    if (sum % N != 0){
        cout << "NO\n";
        return;
    }
    int K = sum / N;

    map<int,int> cnt;
    for (int i=0; i<N; ++i){
        int n = a[i];
        int obj = abs(K-n); 

        if (obj == 0) continue;

        if (!good(obj)){
            cout << "NO\n";
            return;
        }

        int out = getGive(obj);
        int in = getGet(obj);

        if (n > K) swap(out, in);

        cnt[out]++;
        cnt[in]--;
    }

    for (auto [num, c] : cnt){
        if (c != 0){
            cout << "NO\n";
            return;
        }
    }

    cout << "YES\n";
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}