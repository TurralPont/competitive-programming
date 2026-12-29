#include <iostream>
 
using namespace std;
 
int main(){
    int T; cin >> T;
    while(T--){
        long long n, m; cin >> n >> m;
        if (m < n-1){
            cout << "-1\n"; // 5x10^5 < n*(n-1)/2 -> n minimo, que sea entero y se cumpla eso, es 31624
        } else if (n >= 31624){ // cuando ya el maximo de puentes (5e9) sigue sin ser suficiente
            cout << "2\n";
        } else if (m >= n*(n-1)/2){
            cout << "1\n";
        } else {
            cout << "2\n";
        }
    }
    return 0;
}