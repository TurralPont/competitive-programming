#include <iostream>

using namespace std;

bool solve(){
    int N, M; cin >> M >> N;
    if (N==0 && M==0) return false;

    int sum=0, mn=1e9+1;
    for (int i=0; i<N; ++i){
        for (int j=0; j<M; ++j){
            int x; cin >> x;
            sum += x;

            if ((i+j) % 2 == 1) mn = min(mn, x);
        }
    }

    if (N % 2 != 0 || M % 2 != 0){
        cout << sum << '\n';
    } else {
        cout << sum - (mn == 1e9+1 ? 0 : mn) << '\n';
    }
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while(solve());
    return 0;
}