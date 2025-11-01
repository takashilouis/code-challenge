/**
 * PathFinder.h
 * - A* pathfinding algorithm implementation for RTS battle units
 * 
 * References:
 * - https://en.wikipedia.org/wiki/A*_search_algorithm
 * - Red Blob Games: Introduction to A* - https://www.redblobgames.com/pathfinding/a-star/introduction.html
 */

#ifndef PATHFINDER_H
#define PATHFINDER_H

#include <vector>
#include <queue>
#include <map>
#include <set>
#include "Point.h"
#include "BattlefieldMap.h"
using namespace std;

/**
 * pathFinder
 * - Implements A* pathfinding algorithm for battle unit movement
 * 
 * A* is chosen for its optimal balance of speed and accuracy. It uses:
 * - g(n): actual cost from start to node n
 * - h(n): heuristic estimated cost from n to goal (Manhattan distance)
 * - f(n) = g(n) + h(n): total estimated cost
 *
 */
class PathFinder {
public:
    //find path from start to target on the battlefield map.
    //return VECTOR of points representing the path; empty if no path exists
    vector<Point> findPath(const BattlefieldMap& mapBF, 
                                 const Point& start, 
                                 const Point& target);
    
    //get the number of nodes explored during last search
    //return COUNT of explored nodes
    int getNodesExplored() const { return nodesExplored; }

private:
    //internal node structure for A* algorithm
    struct Node{
        Point position;      //grid position
        double gCost;        //actual cost from start
        double hCost;        //heuristic cost to goal
        double fCost;        //total cost (g + h)
        
        Node(const Point& pos, double g, double h) 
            : position(pos), gCost(g), hCost(h), fCost(g + h){}
        
        //comparison for priority queue (min-heap based on fCost)
        bool operator>(const Node& other) const{
            return fCost > other.fCost;
        }
    };

    //get neighbors of a position (4-directional movement)
    //return VECTOR of traversable neighbor positions
    vector<Point> getNeighbors(const BattlefieldMap& mapBF, 
                                     const Point& current
                                     ) const;
    
    //reconstruct path from start to target using parent map
    //return COMPLETE path from start to target
    vector<Point> reconstructPath(const map<Point, Point>& cameFrom,
                                        Point current) const;
    
    int nodesExplored;//nodes explored in last search
};

#endif