#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e9;

bool solve(){
    int N, P; cin >> N >> P;
    if (N == 0) return false;

    string s; cin >> s;

    vector<bool> hadOrder(N+1, false);
    bool par=0;
    int res=0;
    for (int i=0; i<N; ++i){
        if (i-P >= 0 && hadOrder[i-P]) par ^= 1; // stops reaching

        int x = (s[i] == '.') ^ par;
        if (x){
            ++res;
            hadOrder[i] = true;
            par ^= 1;
        }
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