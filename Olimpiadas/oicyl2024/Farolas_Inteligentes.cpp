#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;



int main() {
    double amb, min, max; cin >> amb >> min >> max;
    
    double perc = (amb-min)/(max-min) * 100;
    
    if (perc <= 0){
        cout << "E\n";
    } else if (perc <= 40){
        cout << "D\n";
    } else if (perc < 60){
        cout << "C\n";
    } else if (perc < 100){
        cout << "B\n";
    } else {
        cout << "A\n";
    }
    
    return 0;
}
