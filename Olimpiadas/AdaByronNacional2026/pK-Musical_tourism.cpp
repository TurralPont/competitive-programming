#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

int id(char c){
    if (c == 'R'){
        return 0;
    } else if (c == 'C'){
        return 1;
    } else if (c == 'H'){
        return 2;
    }
    
    return -1;
}

bool solve(){
    int N; cin >> N;
    if (N==0) return false;

    vector<char> a(N);
    for (char & c : a) cin >> c;
    
    vector<int> prevPos(3, -1);
    int res = N+1;
    for (int i=0; i<N; ++i){
        int c = a[i];
        int j = id(c);
        prevPos[j] = i;
        
        int p = min(prevPos[0], min(prevPos[1], prevPos[2]));
        if (p != -1) res = min(res, i-p+1);
    }

    if (res == N+1){
        cout << "NO SE PUEDE\n";
    } else {
        cout << res << '\n';
    }
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while(solve());
    return 0;
}