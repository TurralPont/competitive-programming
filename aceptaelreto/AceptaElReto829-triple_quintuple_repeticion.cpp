#include <iostream>
#include <vector>
#include <string>
#include <map>

using namespace std;

#define int long long
#define pi pair<int,int>

bool solve(){
    int N; cin >> N;
    if (N==0) return false;

    map<pair<int, string>,int> apps;
    for (int i=0; i<N; ++i){
        string s; cin >> s;

        apps[pair<int,string>(i%2, s)]++;
    }

    for (pair<pair<int,string>,int> par : apps){
        int cnt = par.second;
        if (cnt >= 5){
            cout << "SI\n";
            return true;
        }
    }

    cout << "NO\n";
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while(solve());
    return 0;
}