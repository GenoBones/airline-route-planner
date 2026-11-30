# Airline Route Planner - Design

## Purpose

The program will be a terminal-based airline route planner using a weighted graph. The user will be able to display airports and direct flights, check if airports are reachable, find reachable airports, and find the shortest route between two airports.

## Airport Representation

I will use an `Airport` struct containing the airport code and name. The airports will be stored in a vector.

```cpp
struct Airport
{
    string code;
    string name;
};
```

## Flight Representation

Each flight will store the destination airport and the distance to it.

```cpp
struct Flight
{
    int destination;
    double distance;
};
```

## Adjacency List

The graph will use an adjacency list:

```cpp
vector<vector<Flight>> graph;
```

Each position will represent an airport and contain its direct connections. Routes will be bidirectional.

## Airport Lookup

I will use a helper function to search the airport vector by airport code and return its index. Since there are only 12 airports, I do not plan to use a separate hash table for this.

## Priority Queue

Dijkstra's algorithm will use a min-priority queue to find the airport with the smallest current distance. I will also keep track of distances and previous airports so the shortest route can be rebuilt.

## Recursive DFS

Recursive DFS will be used to check if a route exists and to display reachable airports. A visited vector will prevent the program from revisiting the same airport or getting stuck in cycles.

## Route Reconstruction

For the shortest route, I will keep track of the previous airport used to reach each airport. The route can then be followed backward from the destination and reversed before displaying it.

## Main Functions

The main functions will include:

- Loading airports and routes
- Displaying airports
- Displaying direct flights
- Finding an airport index
- Recursive DFS
- Checking whether a route exists
- Displaying reachable airports
- Finding the shortest route
- Displaying network statistics
- Displaying and handling the menu

## Input Validation

The program will check for invalid airport codes and menu choices. The shortest-route feature will also handle the same starting and destination airport and cases where no route exists.