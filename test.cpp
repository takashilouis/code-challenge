/**
 * test.cpp
 * - unit tests for RTS Pathfinding System
 * 
 * Tests cover:
 * - BattlefieldMap functionality
 * - PathFinder algorithm correctness
 * - Edge cases and error handling
 */

#include <iostream>
#include <cassert>
#include <vector>
#include <fstream>
#include "BattlefieldMap.h"
#include "PathFinder.h"
#include "Point.h"
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

//test counter
int tests_run = 0;
int tests_passed = 0;

//simple test runner function
void run_test(const string& test_name, void (*test_func)()){
    cout << test_name << "... " << endl;
    tests_run++;
    try{
        test_func();
        cout << "PASSED" << endl;
        tests_passed++;
    }catch(const exception& e){
        cout << "FAILED - " << e.what() << endl;
    }
}


//test Point class functionalities
void test_point_functionality(){
    Point p1(5, 10);
    Point p2(8, 14);
    Point p3(5, 10);
    
    //test equality
    cout << "Testing equality..." << endl;
    assert(p1 == p3);
    assert(!(p1 == p2));
    
    //test Manhattan distance
    cout << "Testing Manhattan distance..." << endl;
    int distance = p1.manhattanDistance(p2);
    assert(distance == 7);
    
    //test less-than operator
    cout << "Testing less-than operator..." << endl;
    assert(p1 < p2);
}

//test BattlefieldMap loading and basic functionalities
void test_battlefield_map_loading(){
    BattlefieldMap map;
    assert(map.loadFromFile("unit-test/test_map_4x4.json"));
    
    //test map dimensions
    assert(map.getWidth() == 4);
    assert(map.getHeight() == 4);
    
    //test tile values
    assert(map.getTile(Point(0, 0)) == -1);
    assert(map.getTile(Point(2, 0)) == 3);
    assert(map.getTile(Point(0, 1)) == 8.1);
    assert(map.getTile(Point(2, 3)) == 0.5);
}

//test BattlefieldMap traversability
void test_battlefield_map_traversability(){
    BattlefieldMap map;
    map.loadFromFile("unit-test/test_traversal_4x4.json");
    
    //test traversable positions
    assert(map.isTraversable(Point(0, 0)));
    assert(map.isTraversable(Point(1, 1)));
    
    //test non-traversable positions
    assert(!map.isTraversable(Point(2, 0)));
    assert(!map.isTraversable(Point(2, 1)));
    
    //test out of bounds
    assert(!map.isTraversable(Point(-1, 0)));
    assert(!map.isTraversable(Point(4, 0)));
    assert(!map.isTraversable(Point(0, -1)));
    assert(!map.isTraversable(Point(0, 4)));
}

//test BattlefieldMap search functions
void test_battlefield_map_search(){
    BattlefieldMap map;
    map.loadFromFile("unit-test/test_search_4x4.json");
    
    //test finding start position
    Point start = map.findFirstTileExceeding(3.0);
    assert(start.x == 0 && start.y == 1);
    
    //test finding target positions
    vector<Point> targets = map.findTilesByValue(0.5);
    assert(targets.size() == 2);
    assert((targets[0].x == 1 && targets[0].y == 0) || 
           (targets[1].x == 1 && targets[1].y == 0));
    assert((targets[0].x == 3 && targets[0].y == 1) || 
           (targets[1].x == 3 && targets[1].y == 1));
}

//test PathFinder with simple path
void test_pathfinder_simple_path(){
    BattlefieldMap map;
    map.loadFromFile("unit-test/test_simple_path_4x4.json");
    
    PathFinder pathFinder;
    Point start(0, 0);
    Point target(3, 0);
    
    vector<Point> path = pathFinder.findPath(map, start, target);
    
    assert(!path.empty());
    assert(path.size() == 4);
    assert(path[0] == start);
    assert(path[path.size()-1] == target);
    
    //verify path continuity
    for(size_t i = 1; i < path.size(); ++i){
        int dx = abs(path[i].x - path[i-1].x);
        int dy = abs(path[i].y - path[i-1].y);
        assert((dx == 1 && dy == 0) || (dx == 0 && dy == 1));
    }
}

//test PathFinder with obstacles
void test_pathfinder_with_obstacles(){
    BattlefieldMap map;
    map.loadFromFile("unit-test/test_obstacles_4x4.json");
    
    PathFinder pathFinder;
    Point start(0, 0);
    Point target(3, 3);
    
    vector<Point> path = pathFinder.findPath(map, start, target);
    
    assert(!path.empty());
    assert(path[0] == start);
    assert(path[path.size()-1] == target);
    
    //verify no path goes through obstacles
    for(const Point& p : path){
        assert(map.isTraversable(p));
    }
}

//test PathFinder with no path available
void test_pathfinder_no_path(){
    BattlefieldMap map;
    map.loadFromFile("unit-test/test_no_path_4x4.json");
    
    PathFinder pathFinder;
    Point start(0, 0);
    Point target(3, 1);
    
    vector<Point> path = pathFinder.findPath(map, start, target);
    
    assert(path.empty());
}

//test PathFinder edge cases
void test_pathfinder_edge_cases(){
    BattlefieldMap map;
    map.loadFromFile("unit-test/test_edge_cases_4x4.json");
    
    PathFinder pathFinder;
    Point start(0, 0);
    
    //test same start and target
    vector<Point> path = pathFinder.findPath(map, start, start);
    assert(path.size() == 1);
    assert(path[0] == start);
    
    //test invalid start position (obstacle)
    Point obstaclePos(2, 0);
    map.setTile(obstaclePos, 3.0);
    path = pathFinder.findPath(map, obstaclePos, Point(1, 1));
    assert(path.empty());
    
    //test invalid target position (obstacle)
    Point validStart(1, 1);
    path = pathFinder.findPath(map, validStart, obstaclePos);
    assert(path.empty());
}

//test performance with 8x8 map
void test_pathfinder_performance(){
    BattlefieldMap map;
    assert(map.loadFromFile("unit-test/test_performance_8x8.json"));
    
    //find start and target positions from the map
    Point start = map.findFirstTileExceeding(3.0);
    vector<Point> targets = map.findTilesByValue(0.5);
    assert(!targets.empty());
    Point target = targets[0];
    
    PathFinder pathFinder;
    vector<Point> path = pathFinder.findPath(map, start, target);
    
    assert(!path.empty());
    assert(pathFinder.getNodesExplored() > 0);
    assert(pathFinder.getNodesExplored() < 64);
}

int main(){
    cout << "=== RTS Pathfinding System Unit Tests ===" << endl << endl;
    
    //run all tests
    run_test("1. Point functionality", test_point_functionality);
    run_test("2. BattlefieldMap loading", test_battlefield_map_loading);
    run_test("3. BattlefieldMap traversability", test_battlefield_map_traversability);
    run_test("4. BattlefieldMap search functions", test_battlefield_map_search);
    run_test("5. PathFinder simple path", test_pathfinder_simple_path);
    run_test("6. PathFinder with obstacles", test_pathfinder_with_obstacles);
    run_test("7. PathFinder no path available", test_pathfinder_no_path);
    run_test("8. PathFinder edge cases", test_pathfinder_edge_cases);
    run_test("9. PathFinder performance", test_pathfinder_performance);
    
    //print results
    cout << endl << "=== Test Results ===" << endl;
    cout << "Tests run: " << tests_run << endl;
    cout << "Tests passed: " << tests_passed << endl;
    cout << "Tests failed: " << (tests_run - tests_passed) << endl;
    
    if(tests_passed == tests_run){
        cout << "All tests PASSED!" << endl;
        return 0;
    }else{
        cout << "Some tests FAILED!" << endl;
        return 1;
    }
}