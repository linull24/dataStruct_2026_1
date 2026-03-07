#include <iostream>
using namespace std;

int scrub(int a[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i] == a[j]) {
                for (int k = j + 1; k < n; k++) {
                    a[k - 1] = a[k];
                }
                n--;
                j--; 
            }
        }
    }
    return n;
}

int main() {
    int a[6];
    for (int i = 0; i < 6; i++) {
        cin >> a[i];
    }

    int newsize = scrub(a, 6);

    for (int i = 0; i < newsize; i++) {
        cout << a[i] << endl;
    }

    return 0;
}