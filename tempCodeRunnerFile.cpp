#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<string> grid(n);
    for (int i = 0; i < n; i++) cin >> grid[i];

    int wraps = 0;

    for (int i = 0; i < n; i++) {
        bool seenCable = false;
        int crosses = 0;

        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 'C') {
                seenCable = true;
            } else if (grid[i][j] == 'R' && seenCable) {
                // Found a rod after seeing cable
                crosses++;
                seenCable = false;
            }
        }

        wraps += crosses / 2; 
    }

    cout << wraps;
    return 0;
}
