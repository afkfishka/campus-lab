#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;
    if (n < 0 || n > 10000) return 1;
    vector<int> a(n);

    for (int &x : a) cin >> x;
    sort(a.begin(), a.end());

    for (int x : a) cout << x << " ";
    cout << endl;
    return 0;
}
