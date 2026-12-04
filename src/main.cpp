#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <cctype>
#include <queue>
#include <algorithm>

using namespace std;

struct Airport
{
    string code;
    string name;
};

struct Flight
{
    int destination;
    double distance;
};

struct QueueEntry
{
    int airport;
    double distance;
};

// Gives smaller distances higher priority.
struct CompareDistance
{
    bool operator()(const QueueEntry& a, const QueueEntry& b) const
    {
        return a.distance > b.distance;
    }
};


/*
||||||||||||||||||||||||||||||||||||||

         HELPER FUNCTIONS

||||||||||||||||||||||||||||||||||||||
*/

// Qol function to pause the program until the user presses Enter
void pressEnterToContinue()
{
    string input;

    cout << endl;
    cout << "Press Enter to continue...";
    getline(cin, input);
}


// Function to print error messages in red
void printError(const string& message)
{
    cout << endl;
    cout << "\033[31m" << message << "\033[0m" << endl;
    cout << endl;
}


/*
||||||||||||||||||||||||||||||||||||||

            AIRPORT DATA

||||||||||||||||||||||||||||||||||||||
*/

void loadAirports(vector<Airport>& airports)
{
    airports = {
        {"SAN", "San Diego"},
        {"LAX", "Los Angeles"},
        {"SFO", "San Francisco"},
        {"LAS", "Las Vegas"},
        {"PHX", "Phoenix"},
        {"DEN", "Denver"},
        {"DFW", "Dallas/Fort Worth"},
        {"SEA", "Seattle"},
        {"ORD", "Chicago"},
        {"ATL", "Atlanta"},
        {"JFK", "New York"},
        {"MIA", "Miami"}
    };
}


// Returns -1 if the airport doesn't exist
int findAirportIndex(const vector<Airport>& airports,
                     const string& code)
{
    for (int i = 0; i < static_cast<int>(airports.size()); i++)
    {
        if (airports[i].code == code)
        {
            return i;
        }
    }

    return -1;
}


// Reusable function for getting and validating an airport code
int getAirportIndex(const vector<Airport>& airports,
                    const string& prompt)
{
    string code;

    cout << prompt;

    if (!getline(cin, code))
    {
        return -1;
    }

    if (code.empty())
    {
        printError("Airport code cannot be empty.");
        return -1;
    }

    // This way san and SAN both work.
    for (char& ch : code)
    {
        ch = toupper(static_cast<unsigned char>(ch));
    }

    int index = findAirportIndex(airports, code);

    if (index == -1)
    {
        printError("Invalid airport code. Please enter a valid airport code.");
    }

    return index;
}


/*
||||||||||||||||||||||||||||||||||||||

            FLIGHT DATA

||||||||||||||||||||||||||||||||||||||
*/

void addRoute(const vector<Airport>& airports,
              vector<vector<Flight>>& graph,
              const string& start,
              const string& destination,
              double distance)
{
    int startIndex = findAirportIndex(airports, start);
    int destinationIndex = findAirportIndex(airports, destination);

    if (startIndex == -1 || destinationIndex == -1 || distance <= 0)
    {
        return;
    }

    // Each flight goes both ways, so we only have to enter it once.
    graph[startIndex].push_back({destinationIndex, distance});
    graph[destinationIndex].push_back({startIndex, distance});
}


void loadRoutes(const vector<Airport>& airports,
                vector<vector<Flight>>& graph)
{
    graph.resize(airports.size());

    addRoute(airports, graph, "SAN", "LAX", 120);
    addRoute(airports, graph, "SAN", "LAS", 330);
    addRoute(airports, graph, "SAN", "PHX", 355);

    addRoute(airports, graph, "LAX", "SFO", 337);
    addRoute(airports, graph, "LAX", "LAS", 270);
    addRoute(airports, graph, "LAX", "SEA", 954);

    addRoute(airports, graph, "SFO", "SEA", 679);
    addRoute(airports, graph, "SFO", "DEN", 967);

    addRoute(airports, graph, "LAS", "PHX", 255);
    addRoute(airports, graph, "LAS", "DEN", 628);

    addRoute(airports, graph, "PHX", "DEN", 602);
    addRoute(airports, graph, "PHX", "DFW", 868);

    addRoute(airports, graph, "DEN", "DFW", 641);
    addRoute(airports, graph, "DEN", "ORD", 888);

    addRoute(airports, graph, "DFW", "ORD", 802);
    addRoute(airports, graph, "DFW", "JFK", 1391);

    addRoute(airports, graph, "ORD", "JFK", 740);

    // Keeping these separate for testing unreachable airports later.
    addRoute(airports, graph, "ATL", "MIA", 595);
}


/*
||||||||||||||||||||||||||||||||||||||

            DISPLAY FUNCTIONS

||||||||||||||||||||||||||||||||||||||
*/

void displayAllAirports(const vector<Airport>& airports)
{
    cout << endl;
    cout << "AVAILABLE AIRPORTS" << endl;
    cout << "----------------------------------------" << endl;

    for (const Airport& airport : airports)
    {
        cout << airport.code << "     " << airport.name << endl;
    }
}


void displayDirectFlights(const vector<Airport>& airports,
                          const vector<vector<Flight>>& graph)
{
    int index = getAirportIndex(airports, "Enter airport code -> ");

    if (index == -1)
    {
        return;
    }

    cout << endl;
    cout << "Direct flights from " << airports[index].code << ":" << endl;
    cout << "----------------------------------------" << endl;

    if (graph[index].empty())
    {
        cout << "No direct flights available." << endl;
        return;
    }

    for (const Flight& flight : graph[index])
    {
        cout << airports[flight.destination].code
             << "     " << flight.distance
             << " miles" << endl;
    }
}


/*
||||||||||||||||||||||||||||||||||||||

             RECURSIVE DFS

||||||||||||||||||||||||||||||||||||||
*/

void recursiveDFS(const vector<vector<Flight>>& graph,
                  int current, vector<bool>& visited)
{
    if (visited[current])
    {
        return;
    }

    visited[current] = true;

    // Only visit airports we haven't already been to.
    for (const Flight& flight : graph[current])
    {
        if (!visited[flight.destination])
        {
            recursiveDFS(graph, flight.destination, visited);
        }
    }
}


void checkRouteExists(const vector<Airport>& airports,
                      const vector<vector<Flight>>& graph)
{
    int start = getAirportIndex(airports, "Starting airport -> ");

    if (start == -1)
    {
        return;
    }

    int destination = getAirportIndex(airports, "Destination airport -> ");

    if (destination == -1)
    {
        return;
    }

    vector<bool> visited(airports.size(), false);

    recursiveDFS(graph, start, visited);

    cout << endl;

    if (visited[destination])
    {
        cout << "A route exists between " << airports[start].code
             << " and " << airports[destination].code << "." << endl;
    }
    else
    {
        cout << "No route exists between " << airports[start].code
             << " and " << airports[destination].code << "." << endl;
    }
}


void displayReachableAirports(const vector<Airport>& airports,
                              const vector<vector<Flight>>& graph)
{
    int start = getAirportIndex(airports, "Starting airport -> ");

    if (start == -1)
    {
        return;
    }

    vector<bool> visited(airports.size(), false);

    recursiveDFS(graph, start, visited);

    cout << endl;
    cout << "Reachable airports from " << airports[start].code << ":" << endl;
    cout << "----------------------------------------" << endl;

    for (int i = 0; i < static_cast<int>(airports.size()); i++)
    {
        // Don't include the airport we started from.
        if (visited[i] && i != start)
        {
            cout << airports[i].code << "     " << airports[i].name << endl;
        }
    }
}


/*
||||||||||||||||||||||||||||||||||||||

          SHORTEST ROUTE

||||||||||||||||||||||||||||||||||||||
*/

void findShortestRoute(const vector<Airport>& airports,
                       const vector<vector<Flight>>& graph)
{
    int start = getAirportIndex(airports, "Starting airport -> ");

    if (start == -1)
    {
        return;
    }

    int destination = getAirportIndex(airports, "Destination airport -> ");

    if (destination == -1)
    {
        return;
    }

    double infinity = numeric_limits<double>::infinity();
    vector<double> distance(airports.size(), infinity);
    vector<int> previous(airports.size(), -1);

    priority_queue<QueueEntry, vector<QueueEntry>, CompareDistance> pq;

    distance[start] = 0;
    pq.push({start, 0});

    while (!pq.empty())
    {
        QueueEntry entry = pq.top();
        pq.pop();

        int current = entry.airport;

        // Skip old entries if we've already found a shorter route.
        if (entry.distance > distance[current])
        {
            //Testing purposes
        //     cout << "Skipping outdated entry: "
        //  << airports[current].code << " - "
        //  << entry.distance << " miles" << endl;
            continue;
        }

        for (const Flight& flight : graph[current])
        {
            int neighbor = flight.destination;
            double newDistance = distance[current] + flight.distance;

            if (newDistance < distance[neighbor])
            {
                distance[neighbor] = newDistance;
                previous[neighbor] = current;
                pq.push({neighbor, newDistance});
            }
        }
    }

    if (distance[destination] == infinity)
    {
        printError("No route exists between " + airports[start].code
                   + " and " + airports[destination].code + ".");
        return;
    }

    vector<int> route;
    int current = destination;

    // Work backwards from the destination to the starting airport.
    while (current != -1)
    {
        route.push_back(current);
        current = previous[current];
    }

    reverse(route.begin(), route.end());

    cout << endl;
    cout << "Shortest Route:" << endl;

    for (size_t i = 0; i < route.size(); i++)
    {
        cout << airports[route[i]].code;

        if (i + 1 < route.size())
        {
            cout << " -> ";
        }
    }

    cout << endl;
    cout << "Total Distance: " << distance[destination] << " miles" << endl;
}


/*
||||||||||||||||||||||||||||||||||||||

          NETWORK STATISTICS

||||||||||||||||||||||||||||||||||||||
*/

void displayNetworkStatistics(const vector<Airport>& airports,
                              const vector<vector<Flight>>& graph)
{
    int totalConnections = 0;
    int mostConnections = 0;

    string mostConnectedAirport;
    string longestRoute;
    string shortestRoute;

    double longestFlight = 0;
    double shortestFlight = numeric_limits<double>::infinity();

    for (int i = 0; i < static_cast<int>(airports.size()); i++)
    {
        int connections = graph[i].size();

        totalConnections += connections;

        // Keep track of which airport has the most connections.
        if (connections > mostConnections)
        {
            mostConnections = connections;
            mostConnectedAirport = airports[i].code;
        }

        // Find the longest and shortest direct flights.
        for (const Flight& flight : graph[i])
        {
            if (flight.distance > longestFlight)
            {
                longestFlight = flight.distance;
                longestRoute = airports[i].code + " -> "
                             + airports[flight.destination].code;
            }

            if (flight.distance < shortestFlight)
            {
                shortestFlight = flight.distance;
                shortestRoute = airports[i].code + " -> "
                              + airports[flight.destination].code;
            }
        }
    }

    double averageDegree = static_cast<double>(totalConnections)
                           / airports.size();

    // Divide by 2 because each connection is stored twice.
    totalConnections = totalConnections / 2;

    cout << endl;
    cout << "NETWORK STATISTICS" << endl;
    cout << "----------------------------------------" << endl;

    cout << "Total airports: " << airports.size() << endl;
    cout << "Total direct connections: " << totalConnections << endl;

    cout << "Most connected airport: " << mostConnectedAirport
         << " (" << mostConnections << " connections)" << endl;

    cout << "Average degree: " << averageDegree << endl;

    cout << "Longest direct flight: " << longestRoute
         << " (" << longestFlight << " miles)" << endl;

    cout << "Shortest direct flight: " << shortestRoute
         << " (" << shortestFlight << " miles)" << endl;
}


void displayMenu()
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "         AIRLINE ROUTE PLANNER" << endl;
    cout << "========================================" << endl;
    cout << "1. Display All Airports" << endl;
    cout << "2. Display Direct Flights from an Airport" << endl;
    cout << "3. Find Shortest Route" << endl;
    cout << "4. Check Whether a Route Exists" << endl;
    cout << "5. Display Reachable Airports" << endl;
    cout << "6. Display Network Statistics" << endl;
    cout << "7. Exit" << endl;
    cout << "----------------------------------------" << endl;
}


/*
||||||||||||||||||||||||||||||||||||||

              MAIN PROGRAM

||||||||||||||||||||||||||||||||||||||
*/

int main()
{
    vector<Airport> airports;
    vector<vector<Flight>> graph;

    loadAirports(airports);
    loadRoutes(airports, graph);

    int choice = 0;

    while (choice != 7)
    {
        displayMenu();

        cout << "Selection -> ";
        cin >> choice;

        if (cin.eof())
        {
            break;
        }

        // Check for invalid menu selections
        if (cin.fail() || choice < 1 || choice > 7)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            printError("That isn't a valid menu option. Enter 1 through 7.");
            pressEnterToContinue();
            continue;
        }

        // Clears the leftover newline
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << endl;

        switch (choice)
        {
        case 1:
            displayAllAirports(airports);
            break;

        case 2:
            displayDirectFlights(airports, graph);
            break;

        case 3:
            findShortestRoute(airports, graph);
            break;

        case 4:
            checkRouteExists(airports, graph);
            break;

        case 5:
            displayReachableAirports(airports, graph);
            break;

        case 6:
            displayNetworkStatistics(airports, graph);
            break;

        case 7:
            cout << "Closing Airline Route Planner..." << endl;
            break;
        }

        // Pause after each menu action except Exit.
        if (choice != 7)
        {
            pressEnterToContinue();
        }
    }

    return 0;
}