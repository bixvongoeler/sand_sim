#ifndef WORLDGRID_H
#define WORLDGRID_H

#include <stdlib.h>
#include "Element.h"
#include "Config.h"

using namespace std;

enum { TOOL_SAND = 0, TOOL_STONE, TOOL_WATER, TOOL_SMOKE, TOOL_ERASE };

class WorldGrid {
public:
    /**
     * @brief Constructor - initializes the grid with void elements
     */
    WorldGrid();

    /**
     * @brief Destructor - cleans up all allocated memory
     */
    ~WorldGrid();

    /**
     * @brief Updates the grid based on user input
     */
    void update(int toolstate, float toolsize);

    /**
     * @brief Draws the grid to the screen
     */
    void draw();

    /**
     * @brief Simulates one step for all elements
     */
    void stepAll();

    /**
     * @brief Pauses/unpauses the simulation
     */
    bool paused;

    /**
     * @brief Grid of elements
     */
    ElementGrid grid;

private:
    Image worldImage =
        GenImageColor(SimConfig::GRID_WIDTH, SimConfig::GRID_HEIGHT, BLACK);
    Color *pixels = static_cast<Color *>(
        malloc(SimConfig::GRID_WIDTH * SimConfig::GRID_HEIGHT * sizeof(Color)));
    Texture2D worldTexture = LoadTextureFromImage(worldImage);

    /**
     * @brief Creates a cluster of elements at the mouse position
     * @param size Size of the brush in pixels
     * @param type Type of element to place
     */
    void Brush(int size, ElementType type);

    /**
     * @brief Creates a border of stone elements around the grid
     */
    void makeBorder();

    /**
     * @brief Clears all elements from the grid
     */
    void clearAll();

    /**
     * @brief Time of the last brush use
     */
    double lastBrushTime;
};

#endif
