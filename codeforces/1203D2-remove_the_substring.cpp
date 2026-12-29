#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
    string s, t; cin >> s >> t;

    int N = s.size(), M = t.size();

    vector<int> rSub(M);
    int i1=N-1, j1=M-1;
    while(j1 >= 0){
        while (i1 >= 0 && s[i1] != t[j1]) --i1;
        rSub[j1] = i1;
        j1--; i1--;
    }

    int res = 0;
    int j=0;
    for (int i=0; i<N; ++i){
        int ni = (j < M ? rSub[j]-1 : N-1);
        res = max(res, ni-i+1);

        if (j<M && s[i] == t[j]) ++j;
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}