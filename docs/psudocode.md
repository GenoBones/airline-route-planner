# Airline Route Planner - Pseudocode

## Main Program

- Load airports
- Create adjacency list
- Load direct flight connections
- Display menu
- Get user selection
- Call the appropriate function based on the selection
- Repeat until the user selects Exit

## Building the Graph

- Add airport codes and names to the airport vector
- Create an adjacency list with one position for each airport
- For each direct flight:
    - Add the destination and distance to the starting airport's list
    - Add the reverse connection using the same distance

## Airport Lookup

- Go through the airport vector
- If the airport code matches, return its index
- If no match is found, return -1

## Display Direct Flights

- Ask the user for an airport code
- Find the airport index
- If the airport is invalid, display an error
- Otherwise, go through its adjacency list and display each destination and distance

## Recursive DFS

- If the current airport has already been visited, return
- Mark the current airport as visited
- Go through its neighboring airports
- For each unvisited neighbor, recursively call DFS

## Check Whether a Route Exists

- Get the starting and destination airports
- Validate both airports
- Initialize the visited vector
- Run recursive DFS from the starting airport
- If the destination was visited, a route exists
- Otherwise, no route exists

## Display Reachable Airports

- Get and validate the starting airport
- Initialize the visited vector
- Run recursive DFS from the starting airport
- Display all visited airports except the starting airport

## Find Shortest Route (Dijkstra's Algorithm)

- Get and validate the starting and destination airports
- Set all initial distances to infinity
- Set all previous airport indices to -1
- Set the starting airport's distance to 0
- Add the starting airport to the min-priority queue
- While the priority queue is not empty:
    - Get and remove the airport with the smallest distance
    - Skip the entry if a shorter distance has already been found
    - Go through its neighboring airports
    - Calculate the distance to each neighbor through the current airport
    - If the new distance is shorter:
        - Update the neighbor's distance
        - Update its previous airport
        - Add the updated entry to the priority queue
- If the destination is unreachable, display a message
- Otherwise, reconstruct the route and display the total distance

## Priority Queue Operations

- Insert airports with their current known distance
- Retrieve the airport with the smallest distance
- Remove that entry from the queue
- Add a new entry whenever a shorter distance is found
- Skip outdated entries when they are removed

## Route Reconstruction

- Start at the destination airport
- Add the current airport to a route vector
- Follow the previous airport until reaching the starting airport
- Reverse the route vector
- Display the route and total distance

## Network Statistics

- Get the total number of airports from the airport vector
- Go through each airport's adjacency list
- Add up the number of direct connections
- Keep track of the airport with the most connections
- Keep track of the shortest and longest direct flights
- Divide the total number of connections by 2 to avoid double counting
- Calculate the average degree using the total degree divided by the number of airports
- Display the results