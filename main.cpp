/**
 * Take-home Software Project
 * - Design and implement a path-finding algorithm for battle units in a Real-Time Strategy
(RTS) game. This project will test your ability to write clean, maintainable, and efficient
code.
 * 
 * Input:
 * - Battlefield map in JSON file
 * - Battle unit position in JSON file
 * - Target position in JSON file
 * 
 * Output:
 * - A list of positions that a battle unit must travel from its starting position to the target position.
 */

#include <iostream>
#include <iomanip>
#include <fstream>
#include "BattlefieldMap.h"
#include "PathFinder.h"
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

//print a path to console
void printPath(const vector<Point>& path){
    if(path.empty()){
        cout << "  No path found" << endl;
        return;
    }
    
    cout << "  Path (" << path.size() << " steps): ";
    for(size_t i=0;i < path.size();++i){
        cout << "(" << path[i].x << "," << path[i].y << ")";
        if (i < path.size() - 1) cout << " -> ";
    }
    cout << endl;
}

//visualize path on map (ASCII characters with colors)
void visualizePath(const BattlefieldMap& map, const vector<Point>& path,
                   const Point& start, const Point& target){
    //ANSI color codes
    const string RESET = "\033[0m";
    const string RED = "\033[31m";    //obstacles
    const string GREEN = "\033[32m";  //start
    const string YELLOW = "\033[33m"; //target
    const string BLUE = "\033[34m";   //path
    const string CYAN = "\033[36m";   //empty
    
    //create a copy of the map for visualisation
    vector<vector<char>> visual(map.getHeight(), 
                                          vector<char>(map.getWidth(), '.'));
    
    //mark obstacles
    for(int y=0;y<map.getHeight();++y){
        for(int x=0;x<map.getWidth();++x){
            if(!map.isTraversable(Point(x,y))){
                visual[y][x] = '0';
            }
        }
    }
    
    //mark path
    for(const Point& p : path){
        visual[p.y][p.x] = 'P';
    }
    
    //mark start and target
    if(map.isInBounds(start)) visual[start.y][start.x] = 'S';
    if(map.isInBounds(target)) visual[target.y][target.x] = 'T';
    
    //print visualization
    cout << "\nMap Visualization:" << endl;
    cout << "  " << GREEN << "S" << RESET << " = Start, " 
              << YELLOW << "T" << RESET << " = Target, " 
              << BLUE << "P" << RESET << " = Path, " 
              << RED << "0" << RESET << " = Obstacle, " 
              << CYAN << "." << RESET << " = Empty" << endl;
    cout << "   ";
    for(int x = 0; x < map.getWidth(); ++x){
        cout << (x % 10);
    }
    cout << endl;
    
    for(int y = 0; y < map.getHeight(); ++y){
        cout << setw(2) << y << " ";
        for(int x = 0; x < map.getWidth(); ++x){
            char c = visual[y][x];
            
            //apply colors based on character
            if(c == 'S'){
                cout << GREEN << c << RESET;
            }else if(c == 'T'){
                cout << YELLOW << c << RESET;
            }else if(c == 'P'){
                cout << BLUE << c << RESET;
            }else if(c == '0'){
                cout << RED << c << RESET;
            }else{
                cout << CYAN << c << RESET;
            }
        }
        cout << endl;
    }
    cout << endl;
}

int main(int argc, char* argv[]){
    cout << "RTS Battle Unit Pathfinding System" << endl;
    cout << "==================================\n" << endl;
    
    string mapFile = "map.json";
    
    //allow custom map file from command line
    if(argc > 1){
        mapFile = argv[1];
    }
    
    //load map
    BattlefieldMap map;
    if(!map.loadFromFile(mapFile)){
        cerr << "Failed to load map file: " << mapFile << endl;
        return 1;
    }
    
    //find start position (first tile value > 3.0)
    Point start = map.findFirstTileExceeding(3.0);
    
    //find target position (=0.5 in the map)
    vector<Point> targets = map.findTilesByValue(0.5);
    
    if(start.x == -1 || start.y == -1){
        cerr << "Error: No start position (value > 3.0) found in map!" << endl;
        return 1;
    }
    
    if(targets.empty()){
        cerr << "Error: No target position (0.5) found in map!" << endl;
        return 1;
    }
    
    Point target = targets[0];
    
    double startValue = map.getTile(start);
    cout << "Start position: (" << start.x << ", " << start.y 
              << ") with value " << startValue << endl;
    cout << "Target position: (" << target.x << ", " << target.y << ")\n" << endl;
    
    //find path using A* algorithm
    PathFinder pathFinder;
    vector<Point> path = pathFinder.findPath(map, start, target);
    
    //display results
    if(path.empty()){
        cout << "\nNo path found!" << endl;
        return 1;
    }
    
    cout << "\nPath found!" << endl;
    cout << "Nodes explored: " << pathFinder.getNodesExplored() << endl;
    printPath(path);
    
    //visualize the path
    visualizePath(map, path, start, target);
    
    cout << "\n========================================" << endl;
    cout << "Pathfinding completed successfully!" << endl;
    cout << "========================================" << endl;
    
    return 0;
}