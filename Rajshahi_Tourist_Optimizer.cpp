
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <climits>

using namespace std;

const int N = 9;
const int INF = INT_MAX / 2;

string places[N] = {
    "Railway Station",
    "Varendra Museum",
    "Shah Makhdum Dargah",
    "Boro Kuthi",
    "Padma Garden",
    "T-Badh",
    "Rajshahi Zoo",
    "Novo Theatre",
    "RU Shaheed Minar"
};

// Demonstration distances in kilometers.
// Replace these with verified road distances.
int dist[N][N] = {
    {0, 3, 2, 3, 3, 4, 6, 5, 9},
    {3, 0, 3, 2, 3, 4, 7, 6, 10},
    {2, 3, 0, 2, 2, 3, 6, 5, 9},
    {3, 2, 2, 0, 1, 2, 5, 4, 8},
    {3, 3, 2, 1, 0, 2, 5, 4, 8},
    {4, 4, 3, 2, 2, 0, 4, 5, 9},
    {6, 7, 6, 5, 5, 4, 0, 3, 5},
    {5, 6, 5, 4, 4, 5, 3, 0, 6},
    {9, 10, 9, 8, 8, 9, 5, 6, 0}
};

void showLocations() {
    cout << "\n===== TOURIST LOCATIONS =====\n";

    for (int i = 0; i < N; i++) {
        cout << i << ". " << places[i] << endl;
    }
}

void showDistanceMatrix() {
    cout << "\n===== DISTANCE MATRIX (KM) =====\n";

    cout << setw(23) << "Location";

    for (int i = 0; i < N; i++) {
        cout << setw(5) << i;
    }

    cout << endl;

    for (int i = 0; i < N; i++) {
        cout << setw(23) << places[i];

        for (int j = 0; j < N; j++) {
            cout << setw(5) << dist[i][j];
        }

        cout << endl;
    }
}

void findShortestTour() {

    const int M = N - 1;
    const int TOTAL = 1 << M;

    vector<vector<int>> dp(
        TOTAL, vector<int>(M, INF)
    );

    vector<vector<int>> parent(
        TOTAL, vector<int>(M, -1)
    );

    // Starting from Railway Station
    for (int i = 0; i < M; i++) {
        int mask = 1 << i;
        dp[mask][i] = dist[0][i + 1];
    }

    // Dynamic Programming with Bitmasking
    for (int mask = 1; mask < TOTAL; mask++) {

        for (int u = 0; u < M; u++) {

            if (!(mask & (1 << u)))
                continue;

            if (dp[mask][u] == INF)
                continue;

            for (int v = 0; v < M; v++) {

                if (mask & (1 << v))
                    continue;

                int newMask = mask | (1 << v);

                int newCost =
                    dp[mask][u] +
                    dist[u + 1][v + 1];

                if (newCost < dp[newMask][v]) {

                    dp[newMask][v] = newCost;
                    parent[newMask][v] = u;
                }
            }
        }
    }

    // Return to Railway Station
    int fullMask = TOTAL - 1;
    int minDistance = INF;
    int last = -1;

    for (int i = 0; i < M; i++) {

        int totalCost =
            dp[fullMask][i] + dist[i + 1][0];

        if (totalCost < minDistance) {
            minDistance = totalCost;
            last = i;
        }
    }

    // Reconstruct the shortest route
    vector<int> route;
    int mask = fullMask;
    int current = last;

    while (current != -1) {

        route.push_back(current + 1);

        int previous = parent[mask][current];

        mask ^= (1 << current);

        current = previous;
    }

    route.push_back(0);
    reverse(route.begin(), route.end());

    // Display Result
    cout << "\n================================\n";
    cout << "       OPTIMIZED TOUR ROUTE\n";
    cout << "================================\n";

    for (int i = 0; i < route.size(); i++) {

        cout << places[route[i]];

        if (i != route.size() - 1)
            cout << "\n       |\n       V\n";
    }

    cout << "\n\nTotal Minimum Distance: "
         << minDistance << " KM\n";

    cout << "Total Locations Visited: " << N - 1 << endl;

    cout << "Starting Point: Railway Station\n";
    cout << "Ending Point: Railway Station\n";

    cout << "================================\n";
}

int main() {

    int choice;

    do {

        cout << "\n";
        cout << "====================================\n";
        cout << "   RAJSHAHI TOURIST ROUTE OPTIMIZER\n";
        cout << "====================================\n";

        cout << "1. Show Tourist Locations\n";
        cout << "2. Show Distance Matrix\n";
        cout << "3. Find Optimized Tourist Route\n";
        cout << "4. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                showLocations();
                break;

            case 2:
                showDistanceMatrix();
                break;

            case 3:
                findShortestTour();
                break;

            case 4:
                cout << "\nThank You For Using The System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 4);

    return 0;
}
