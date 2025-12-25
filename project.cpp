#include <iostream>
#include <climits>
#include <queue>
using namespace std;
#define MAX 10
// Graph Class 
class Graph {
    int vertices;
    int adj[MAX][MAX];
public:
    Graph(int v = 0) {
        vertices = v;
        for (int i = 0; i < MAX; i++)
            for (int j = 0; j < MAX; j++)
                adj[i][j] = 0;
    }
    void setVertices(int v) {
        vertices = v;
    }
    void addEdge(int u, int v, int d) {
        if (u < 0 || v < 0 || u >= vertices || v >= vertices)
            throw "Location index out of range!";
        if (d <= 0)
            throw "Distance must be a positive number!";

        adj[u][v] = d;
        adj[v][u] = d;
    }
    // Dijkstra using Min Heap 
    void dijkstra(int src, int dest, bool peakTraffic) {
        if (src < 0 || dest < 0 || src >= vertices || dest >= vertices)
            throw "Invalid restaurant or customer location!";

        int dist[MAX];
        bool visited[MAX];
        for (int i = 0; i < vertices; i++) {
            dist[i] = INT_MAX;
            visited[i] = false;
        }

        // Min heap: (distance, vertex)
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        dist[src] = 0;
        pq.push({0, src});
        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();
            if (visited[u])
                continue;
            visited[u] = true;
            for (int v = 0; v < vertices; v++) {
                if (adj[u][v] && !visited[v] &&
                    dist[u] + adj[u][v] < dist[v]) {
                    dist[v] = dist[u] + adj[u][v];
                    pq.push({dist[v], v});
                }
            }
        }
        if (dist[dest] == INT_MAX)
            throw "No delivery route exists between these locations!";
        // Accurate Time Calculation 
        double speed = peakTraffic ? 25.0 : 40.0;   // km/h
        double timeMinutes = (dist[dest] / speed) * 60;
        cout << "\n----------------------------------------";
        cout << "\nShortest Distance Found : " << dist[dest] << " km";
        cout << "\nTraffic Condition       : "
             << (peakTraffic ? "Peak Traffic" : "Normal Traffic");
        cout << "\nAverage Speed           : " << speed << " km/h";
        cout << "\nEstimated Delivery Time : " << timeMinutes << " minutes";
        cout << "\n----------------------------------------\n";
    }
};
// Safe Input
int safeInput() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(100, '\n');
        cout << "Invalid input! Please enter a NUMBER: ";
    }
    return x;
}
// Main Program
int main() {
    Graph g;
    bool graphReady = false;
    int choice;
    cout << "=================================================\n";
    cout << "        FOOD DELIVERY ROUTE PLANNER SYSTEM       \n";
    cout << "=================================================\n";
    cout << "This program finds the shortest delivery route\n";
    cout << "from a restaurant to one or more customers.\n";
    do {
        cout << "\nMAIN MENU\n";
        cout << "-----------------------------------------------\n";
        cout << "1. Create Locations (Restaurants + Customers)\n";
        cout << "2. Add Routes (Road distances between locations)\n";
        cout << "3. Start Food Delivery\n";
        cout << "4. Exit Program\n";
        cout << "-----------------------------------------------\n";
        cout << "Enter your choice (1 - 4): ";
        choice = safeInput();
        try {
            if (choice == 1) {
                cout << "\nCREATE LOCATIONS\n";
                cout << "-----------------------------------------------\n";
                cout << "Each location is represented by an index number.\n";
                cout << "Example:\n";
                cout << "0 = Restaurant\n1 = Customer\n2 = Customer\n\n";
                cout << "Enter total number of locations (2 - 10): ";
                int locations = safeInput();
                if (locations < 2 || locations > MAX)
                    throw "Number of locations must be between 2 and 10!";
                g.setVertices(locations);
                graphReady = true;
                cout << "Locations created successfully!\n";
                cout << "You may now add routes.\n";
            }
            else if (choice == 2) {
                if (!graphReady)
                    throw "Please create locations first!";
                cout << "\nADD ROUTES\n";
                cout << "-----------------------------------------------\n";
                cout << "A route is a road between two locations.\n";
                cout << "You will enter:\n";
                cout << "Start Index  End Index  Distance (km)\n\n";
                cout << "Enter number of routes to add: ";
                int edges = safeInput();
                for (int i = 0; i < edges; i++) {
                    cout << "\nRoute " << i + 1 << endl;
                    cout << "Enter start location index: ";
                    int u = safeInput();
                    cout << "Enter end location index: ";
                    int v = safeInput();
                    cout << "Enter distance in km: ";
                    int d = safeInput();
                    g.addEdge(u, v, d);
                    cout << "Route added successfully.\n";
                }
            }
            else if (choice == 3) {
                if (!graphReady)
                    throw "Please create locations and routes first!";
                cout << "\nSTART DELIVERY\n";
                cout << "-----------------------------------------------\n";
                cout << "Enter the location index of the restaurant: ";
                int restaurant = safeInput();
                cout << "Enter number of customers to deliver food to: ";
                int customers = safeInput();
                cout << "\nSelect Traffic Condition:\n";
                cout << "1. Normal Traffic (No delay)\n";
                cout << "2. Peak Traffic (Slower speed)\n";
                cout << "Enter choice (1 or 2): ";
                int traffic = safeInput();
                bool peak = (traffic == 2);
                for (int i = 0; i < customers; i++) {
                    cout << "\nEnter location index for Customer " << i + 1 << ": ";
                    int customer = safeInput();
                    cout << "Calculating best delivery route...\n";
                    g.dijkstra(restaurant, customer, peak);
                }
                cout << "\nAll deliveries completed successfully!\n";
            }
            else if (choice == 4) {
                cout << "\nThank you for using the system.\n";
                cout << "Program exited safely.\n";
            }
            else {
                cout << "Invalid menu choice! Please select 1 to 4.\n";
            }
        }
        catch (const char* msg) {
            cout << "\nERROR: " << msg << endl;
        }
    } while (choice != 4);
    return 0;
}
