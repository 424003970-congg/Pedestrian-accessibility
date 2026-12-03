#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;


struct Asset {
    int id;
    string name;
    string location;
    string status;
};

struct Request {
    int requestId;
    int assetId;
    int urgency;
    int arrivalOrder;
    string issue;
};


struct RoadNetwork {

    vector<string> names = {
        "A - Engineering Office", "B - Civic Walk", "C - School Ramp",
        "D - Library Crossing",   "E - Transit Walk", "F - Hospital Entrance",
        "G - Closed Footpath"
    };
    vector<vector<int>> adj = {
        {1, 3},
        {0, 2},
        {1, 3},
        {0, 2, 4},
        {3, 5},
        {4},
        {}
    };


    void findShortestPath(int target) {
        vector<int> parent(7, -1);
        vector<bool> visited(7, false);
        queue<int> q;

        visited[0] = true;
        q.push(0);

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            if (curr == target) break;

            for (int neighbor : adj[curr]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    parent[neighbor] = curr;
                    q.push(neighbor);
                }
            }
        }

        if (!visited[target]) {
            cout << "[BFS] No route from A to " << names[target] << " (Unreachable).\n";
            return;
        }


        vector<int> path;
        for (int v = target; v != -1; v = parent[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end());

        cout << "[BFS] Shortest Route (" << path.size() - 1 << " links): ";
        for (size_t i = 0; i < path.size(); ++i) {
            cout << char('A' + path[i]) << (i + 1 < path.size() ? " -> " : "\n");
        }
    }
};


int main() {
    RoadNetwork cityMap;
    vector<Asset> assetList = {
        {101, "Curb Ramp North", "F", "Needs Repair"},
        {105, "Tactile Paving Block", "B", "Operational"},
        {111, "Audible Crossing Unit", "G", "Needs Repair"}
    };

    int choice = -1;


    while (choice != 0) {
        cout << "\n=== Group 14: Pedestrian Accessibility System ===\n";
        cout << "1. Add / Load Asset\n";
        cout << "2. Search Asset by ID (BST vs Hash Table)\n";
        cout << "3. List All Assets (BST In-Order)\n";
        cout << "4. Add Maintenance Request\n";
        cout << "5. View Top Priority Request (Binary Heap)\n";
        cout << "6. Dispatch Next Request (Heap + BFS Route)\n";
        cout << "7. Show Sorted Asset Report (By Name)\n";
        cout << "8. Inspect Hash Table Buckets (Collision Check)\n";
        cout << "9. Test Shortest Route (BFS Map Check)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "[TODO] Insert asset into BST and Hash Table.\n";
                break;
            case 2:
                cout << "[TODO] Compare BST search vs Hash Table lookup.\n";
                break;
            case 3:
                cout << "\n--- Current Assets ---\n";
                for (const auto& a : assetList) {
                    cout << "ID: " << a.id << " | " << a.name
                         << " | Node: " << a.location << " | " << a.status << "\n";
                }
                break;
            case 4:
                cout << "[TODO] Push new request into Max-Heap.\n";
                break;
            case 5:
                cout << "[TODO] Peek highest urgency request from Heap.\n";
                break;
            case 6:
                cout << "[Demo Dispatch] Checking route to Hospital Entrance (F)...\n";
                cityMap.findShortestPath(5); // 5 = Node F
                break;
            case 7:
                cout << "[TODO] Run comparison sort by asset name.\n";
                break;
            case 8:
                cout << "[TODO] Print hash buckets to show collision chain.\n";
                break;
            case 9: {
                char dest;
                cout << "Enter destination node (A-G): ";
                cin >> dest;
                dest = toupper(dest);
                if (dest >= 'A' && dest <= 'G') {
                    cityMap.findShortestPath(dest - 'A');
                } else {
                    cout << "Invalid node.\n";
                }
                break;
            }
            case 0:
                cout << "Exiting system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
