#include <fstream>
#include <iostream>
#include <string>
using namespace std;

int main() {
    ifstream in("input.txt");
    ofstream out("result.txt");
    if (!in || !out) return 1;
    string s;
    int count = 0;
    while (getline(in, s)) {
        out << ++count << ". " << s << endl;
    }
    cout << "Lines: " << count << endl;
    return 0;
}
