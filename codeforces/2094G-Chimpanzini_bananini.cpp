#include <iostream>
#include <vector>
#include <deque>

using namespace std;

#define int long long

void solve(){
    int Q; cin >> Q;

    int M=0;
    deque<int> arr;
    bool rev=false;
    int rizz=0, sum=0;
    while (Q--){
        int s; cin >> s;

        if (s == 1){
            int last;
            if (rev){
                last = arr.front();
                arr.pop_front();
                arr.push_back(last);
            } else {
                last = arr.back();
                arr.pop_back();
                arr.push_front(last);
            }

            rizz += sum;
            rizz -= last * M;
        } else if (s == 2){
            rev ^= 1;

            rizz = sum*(M+1) - rizz;
        } else if (s == 3){
            int k; cin >> k;
            ++M;

            if (rev){
                arr.push_front(k);
            } else {
                arr.push_back(k);
            }
            rizz += k*M;
            sum += k;   
        }

        cout << rizz << '\n';
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}