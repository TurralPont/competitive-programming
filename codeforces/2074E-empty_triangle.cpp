#include <iostream>
#include <vector>
#include <random>
#include <ctime>

using namespace std;

int ask(vector<int> & ps){
    cout << "? " << ps[0] << ' ' << ps[1] << ' ' << ps[2] << endl;
    int x; cin >> x;

    if (x == -1) exit(0);
    return x;
}

int say(vector<int> & ps){
    cout << "! " << ps[0] << ' ' << ps[1] << ' ' << ps[2] << endl;

    int x; cin >> x;
    if (x == -1) exit(0);
    return x;
}

int N;
mt19937 rng(time(nullptr));

void solve(){

    int a = rng() % N + 1;

    int b = rng() % (N-1) + 1; 
    if (b == a) ++b;

    int c = rng() % (N-2) + 1;
    if (c == a || c == b) ++c;
    if (c == a || c == b) ++c;

    vector<int> ps = {a,b,c};
    int ans = ask(ps);
    while (ans != 0){
        int ch = rng() % 3;
        ps[ch] = ans;

        ans = ask(ps);
    }
    N = say(ps);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    cin >> N;
    while (T--) solve();
    return 0;
}