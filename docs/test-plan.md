# Airline Route Planner - Test Plan

## Testing Strategy

I plan to test each feature as it is implemented and document
the results below. Once the program is complete, I will go
through the tests again to make sure nothing broke during
development.

I will test normal inputs, invalid inputs, and some of the
more important edge cases involving DFS and Dijkstra's
algorithm.


## Basic Functionality

### Test 1 - Display All Airports
- Input: Option 1
- Expected Result: All 12 airports displayed
- Actual Result:
- Pass/Fail: Pass

### Test 2 - Display Direct Flights
- Input: Option 2, SAN
- Expected Result: LAX, LAS and PHX displayed with distances
- Actual Result:
- Pass/Fail: Pass

### Test 3 - Bidirectional Routes
- Input: Option 2, LAX
- Expected Result: SAN is listed as a direct connection
- Actual Result:
- Pass/Fail:

### Test 4 - Invalid Airport
- Input: Option 2, ABC
- Expected Result: Red error message and pause
- Actual Result:
- Pass/Fail: Pass

### Test 5 - Invalid Menu Option
- Input: 9
- Expected Result: Red error message and pause
- Actual Result:
- Pass/Fail: Pass

### Test 6 - Invalid Menu Input
- Input: abc
- Expected Result: Red error message and pause
- Actual Result:
- Pass/Fail: Pass

### Test 7 - Exit Program
- Input: Option 7
- Expected Result: Program closes
- Actual Result:
- Pass/Fail: Pass


## Dijkstra's Algorithm

### Test 8 - Direct Route
- Input: SAN to LAX
- Expected Result: SAN -> LAX, 120 miles
- Actual Result:
- Pass/Fail: Pass

### Test 9 - Route With Multiple Flights
- Input: SAN to ORD
- Expected Result: SAN -> PHX -> DEN -> ORD, 1845 miles
- Actual Result:
- Pass/Fail: Pass

### Test 10 - Multiple Possible Routes
- Input: SAN to DEN
- Expected Result: SAN -> PHX -> DEN, 957 miles
- Actual Result:
- Pass/Fail: Pass

### Test 11 - Outdated Priority Queue Entry
- Input: SAN to ORD
- Expected Result: DEN improves from 958 to 957 miles.
  The outdated entry is skipped.
- Actual Result:
- Pass/Fail: Pass

### Test 12 - Same Airport
- Input: SAN to SAN
- Expected Result: SAN only, 0 miles
- Actual Result:
- Pass/Fail: Pass

### Test 13 - Unreachable Destination
- Input: SAN to MIA
- Expected Result: No route exists
- Actual Result:
- Pass/Fail: Pass

### Test 14 - Route Reconstruction
- Input: ORD to SAN
- Expected Result: ORD -> DEN -> PHX -> SAN, 1845 miles
- Actual Result:
- Pass/Fail: Pass


## Recursive DFS

### Test 15 - Reachable Destination
- Input: SAN to JFK
- Expected Result: Route exists
- Actual Result:
- Pass/Fail:

### Test 16 - Unreachable Destination
- Input: SAN to ATL
- Expected Result: No route exists
- Actual Result:
- Pass/Fail: Pass

### Test 17 - Display Reachable Airports
- Input: SAN
- Expected Result: 9 other reachable airports without duplicates
- Actual Result:
- Pass/Fail: Pass


### Test 18 - Graph Containing Cycles
- Input: SAN
- Expected Result: DFS finishes without infinite recursion
- Actual Result:
- Pass/Fail: Pass


## Network Statistics

### Test 19 - Airport Count
- Input: Option 6
- Expected Result: 12 airports
- Actual Result:
- Pass/Fail: Pass

### Test 20 - Connection Count
- Input: Option 6
- Expected Result: 18 direct connections
- Actual Result:
- Pass/Fail: Pass

### Test 21 - Most Connected Airport
- Input: Option 6
- Expected Result: DEN with 5 connections
- Actual Result:
- Pass/Fail: Pass

### Test 22 - Average Degree
- Input: Option 6
- Expected Result: 3 connections per airport
- Actual Result:
- Pass/Fail: Pass

### Test 23 - Longest Flight
- Input: Option 6
- Expected Result: DFW to JFK, 1391 miles
- Actual Result:
- Pass/Fail: Pass

### Test 24 - Shortest Flight
- Input: Option 6
- Expected Result: SAN to LAX, 120 miles
- Actual Result:
- Pass/Fail: Pass