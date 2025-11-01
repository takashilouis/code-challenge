/**
 * BattlefieldMap.h
 * - Battlefield map representation and JSON parsing
 * 
 * Reference: RiskyLab Tilemap Editor JSON format
 */

#ifndef BATTLEFIELD_MAP_H
#define BATTLEFIELD_MAP_H

#include <vector>
#include <string>
#include "Point.h"
#include "json.hpp"

using json = nlohmann::json;
using namespace std;
/**
 * BattlefieldMap class
 * - represents a battlefield terrain map loaded from JSON
 * 
 * The map has following tile values:
 *  -1: ground terrain (traversable)
 *  3: elevated terrain (obstacle, non-traversable)
 *  Other values: battle unit positions (default is 8.1, but we can have other values), target position (0.5)
 */
class BattlefieldMap {
public:
    //load map from JSON file (RiskyLab Tilemap Editor format)
    //return TRUE if successful, FALSE otherwise
    bool loadFromFile(const string& filename);
    
    //check if a position is valid and traversable
    //return TRUE if position is within bounds and not an obstacle
    bool isTraversable(const Point& p) const;
    
    //check if a position is within map bounds
    //return TRUE if position is within bounds, FALSE otherwise
    bool isInBounds(const Point& p) const;
    
    //get the tile value at a specific position
    //return TILE value, or 3 (obstacle) if out of bounds
    double getTile(const Point& p) const;
    
    //set the tile value at a specific position
    void setTile(const Point& p, double value);
    
    //find positions with a specific value
    //return VECTOR of points with that value
    vector<Point> findTilesByValue(double value) const;
    
    //find first position where tile value exceeds threshold
    //return FIRST point with value > threshold, or Point(-1, -1) if not found
    Point findFirstTileExceeding(double threshold) const;

    //get map width
    int getWidth() const { return width; }
    
    //get map height
    int getHeight() const { return height; }
    
    //get the raw grid data
    const vector<vector<double>>& getGrid() const { return grid; }

private:
    vector<vector<double>> grid;  //2D grid of tile values
    int width;                    //map width in tiles
    int height;                   //map height in tiles
    int tileWidth;                //tile width in pixels
    int tileHeight;               //tile height in pixels
};

#endif