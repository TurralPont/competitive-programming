#include <iostream>
#include <vector>
#include <string> 
#include <map>

using namespace std;

#define int long long

bool isDivided(string & s, vector<int> & cnt, int N){ // smae num of x char in 1º half than in 2º
    vector<int> cnt1(26, 0);
    for (int i=0; i<N/2; ++i){
        int c = s[i]-'a';
        cnt1[c]++;
    }

    for (int i=0; i<26; ++i){
        if (2*cnt1[i] != cnt[i]) return false;
    }

    return true;
}

void solve(){
    int N;
    string s; cin >> s;
    N = s.size();

    vector<int> cnt(26, 0);
    for (char c : s) cnt[c-'a']++;

    int l=-1;
    for (int i=0; i<N/2; ++i){
        if (s[i] != s[N-i-1]){
            l = i;
            break;
        }
    }

    if (l == -1 || isDivided(s, cnt, N)){
        int r=-2;
        for (int i=N/2-1; i>=0; --i){
            if (s[i] != s[N-i-1]){
                r = i;
                break;
            }
        }

        cout << r-l+1 << '\n';
        return;
    }

    int r = N-l-1;
    int l1=0;
    vector<int> aux(26,0);
    while (l1 < N/2){
        int c = s[l1]-'a';
        aux[c]++;

        if (aux[c] > cnt[c]/2){
            
            break;
        }
        ++l1;
    }

    int r1=N-1;
    aux.assign(26,0);
    while (r1 >= N/2){
        int c = s[r1]-'a';
        aux[c]++;

        if (aux[c] > cnt[c]/2){
            
            break;
        }
        --r1;
    }

    int res = min(r-l1+1, r1-l+1);
    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}