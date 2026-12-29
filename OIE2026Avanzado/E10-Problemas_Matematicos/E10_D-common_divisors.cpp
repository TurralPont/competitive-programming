#include <iostream>
#include <vector>

using namespace std;

const int MAX = 1e6+1;

void solve(){
    int N; cin >> N;

    vector<int> cnt(MAX+1, 0);
    for (int i=0; i<N; ++i){
        int x; cin >> x;
        cnt[x]++;
    }

    vector<int> divs(MAX+1, 0);
    for (int i=1; i <= MAX; ++i){
        for (int j=i; j <= MAX; j += i){
            divs[i] += cnt[j];
        }
    }

    for (int i=MAX; i>=1; --i){
        if (divs[i] >= 2){
            cout << i << '\n';
            return;
        }
    }

    cout << "-1\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}