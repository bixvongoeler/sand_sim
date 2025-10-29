#include "WorldGrid.h"
#include <algorithm>
#include <random>

WorldGrid::WorldGrid()
{
    // Initialize the grid with void elements
    grid = new Element **[SimConfig::GRID_WIDTH];
    for (int i = 0; i < SimConfig::GRID_WIDTH; i++) {
        grid[i] = new Element *[SimConfig::GRID_HEIGHT];
        for (int j = 0; j < SimConfig::GRID_HEIGHT; j++) {
            grid[i][j] = new Void(i, j,
                                  grid); // Initialize with void elements
        }
    }

    paused = false;
    lastBrushTime = 0;
}

WorldGrid::~WorldGrid()
{
    // Clean up all allocated memory
    for (int i = 0; i < SimConfig::GRID_WIDTH; i++) {
        for (int j = 0; j < SimConfig::GRID_HEIGHT; j++) {
            delete grid[i][j];
        }
        delete[] grid[i];
    }
    delete[] grid;
}

std::random_device rd;
std::default_random_engine rng(rd());

/*

each char represents a xy pair initially in row major order (a = 0,0 b = 0,1 c = 0,2 d = 0,3 e = 0,4 f = 1,0 etc.)

in:
a b c d e
f g h i j
k l m n o
p q r s t
u v w x y

out:
small chunks will switch places with each other. For example:
a b
f g

could switch with
r s
wx

make it random, but clustered (the clusters should be organically shaped not just squares or rects)

*/
// void block_shuffle(std::vector<pair<int, int>>& positions) {
//     for (int i = 0; i < 10; i++) {
//         int j = rng() % positions.size();
//         std::swap(positions[i], positions[j]);
//     }
// }

std::mt19937 mrng(std::random_device{}());

void organicShuffle(std::vector<pair<int, int>> &input, int diam)
{
    for (int i = 0; i < 40; i++) {
        auto spot1 = input.begin() + rng() % input.size();
        auto spot2 = input.begin() + rng() % input.size();
        std::shuffle(spot1, spot2, mrng);
    }
}

void WorldGrid::Brush(int size, ElementType type)
{
    // Apply a cooldown to prevent too rapid use
    // if (GetTime() - lastBrushTime < SimConfig::BRUSH_COOLDOWN) {
    //     return;
    // }

    // printf("GetTime: %f\n", GetTime());
    // printf("LastBrushTime: %f\n", lastBrushTime);
    // printf("Diff: %f\n", GetTime() - lastBrushTime);
    // lastBrushTime = GetTime();

    // Get mouse position in grid coordinates
    int x = GetMouseX() / SimConfig::SCALE;
    int y = GetMouseY() / SimConfig::SCALE;

    // Validate mouse position is within grid bounds
    if (x < 1 || x >= SimConfig::GRID_WIDTH - 1 || y < 1 ||
        y >= SimConfig::GRID_HEIGHT - 1) {
        return;
    }

    // Create elements in a circular pattern around the mouse position
    int diam = (size * 2) + 1;
    const size_t max_elems = diam * diam;
    std::vector<pair<int, int>> positions(max_elems);

    int idx = 0;
    for (int j = -size; j < size + 1; j++) {
        for (int i = -size; i < size + 1; i++) {
            if (x + i < 1 || x + i >= SimConfig::GRID_WIDTH - 1 || y + j < 1 ||
                y + j >= SimConfig::GRID_HEIGHT - 1) {
                positions[idx++] = { -1, -1 };
                continue;
            }
            // Skip if outside circular brush bounds
            int raged_i = std::abs(i);
            int raged_j = std::abs(j);
            if (type == SAND || type == WATER) {
                raged_i += rng() % (size / 2);
                raged_j += rng() % (size / 2);
            }
            if (raged_i * raged_i + raged_j * raged_j >= size * size) {
                positions[idx++] = { -1, -1 };
                continue;
            }
            positions[idx++] = { x + i, y + j };
        }
    }
    // organicShuffle(positions, diam);

    for (auto &pos : positions) {
        int i = pos.first;
        int j = pos.second;
        if (i < 0 || j < 0) {
            continue; // Skip invalid positions
        }

        if (type == VOID) {
            // Remove existing element and replace with Void
            if (grid[i][j]->getState() != AIR) {
                delete grid[i][j];
                grid[i][j] = new Void(i, j, grid);
            }
        } else if (grid[i][j]->getState() == AIR) {
            // Replace air with the requested element type
            ElementPtr oldElement = grid[i][j];

            switch (type) {
            case SAND:
                // Create a sparser pattern for sand
                // if (i % 2 == 0 && j % 2 == 0) {
                //     continue;
                // }
                if (rng() % 2 == 0) {
                    continue;
                }
                grid[i][j] = new Sand(i, j, grid);
                break;

            case WATER:
                grid[i][j] = new Water(i, j, grid);
                break;

            case STONE:
                grid[i][j] = new Stone(i, j, grid);
                break;

            case SMOKE:
                // Create a sparser pattern for smoke
                if (rng() % 2 == 0) {
                    continue;
                }
                grid[i][j] = new Smoke(i, j, grid);
                break;

            default:
                // Default to Void if the type is unrecognized
                grid[i][j] = new Void(i, j, grid);
                break;
            }

            // Delete the old element after creating the new one
            delete oldElement;
        }
    }

    // for (int i = -size; i < size + 1; i++) {
    //     for (int j = -size; j < size + 1; j++) {
    //         // Skip if outside circular brush bounds
    //         if (i * i + j * j >= size * size) {
    //             continue;
    //         }

    //         // Skip if outside grid bounds
    //         if (x + i < 1 || x + i >= SimConfig::GRID_WIDTH - 1 ||
    //             y + j < 1 || y + j >= SimConfig::GRID_HEIGHT - 1) {
    //             continue;
    //         }

    //         // Apply the appropriate element type
    //         if (type == VOID) {
    //             // Remove existing element and replace with Void
    //             if (grid[x + i][y + j]->getState() != AIR) {
    //                 delete grid[x + i][y + j];
    //                 grid[x + i][y + j] = new Void(x + i, y + j, grid);
    //             }
    //         } else if (grid[x + i][y + j]->getState() == AIR) {
    //             // Replace air with the requested element type
    //             ElementPtr oldElement = grid[x + i][y + j];

    //             switch (type) {
    //                 case SAND:
    //                     // Create a sparser pattern for sand
    //                     if (i % 2 == 0 && j % 2 == 0) {
    //                         continue;
    //                     }
    //                     grid[x + i][y + j] = new Sand(x + i, y + j, grid);
    //                     break;

    //                 case WATER:
    //                     grid[x + i][y + j] = new Water(x + i, y + j, grid);
    //                     break;

    //                 case STONE:
    //                     grid[x + i][y + j] = new Stone(x + i, y + j, grid);
    //                     break;

    //                 case SMOKE:
    //                     // Create a sparser pattern for smoke
    //                     if (i % 2 == 0 && j % 2 == 0) {
    //                         continue;
    //                     }
    //                     grid[x + i][y + j] = new Smoke(x + i, y + j, grid);
    //                     break;

    //                 default:
    //                     // Default to Void if the type is unrecognized
    //                     grid[x + i][y + j] = new Void(x + i, y + j, grid);
    //                     break;
    //             }

    //             // Delete the old element after creating the new one
    //             delete oldElement;
    //         }
    //     }
    // }
}

void WorldGrid::update(int toolstate, float toolsize)
{
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        if ((GetMouseY() > (SimConfig::GUI_SCALE * 10))) {
            int brushsize = static_cast<int>(std::round(toolsize));
            switch (toolstate) {
            case TOOL_SAND:
                Brush(brushsize, SAND);
                break;
            case TOOL_STONE:
                Brush(brushsize, STONE);
                break;
            case TOOL_WATER:
                Brush(brushsize, WATER);
                break;
            case TOOL_SMOKE:
                Brush(brushsize, SMOKE);
                break;
            case TOOL_ERASE:
                Brush(brushsize, VOID);
                break;
            default:
                break;
            }
            // Handle user input for placing particles
            // if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            //     if (IsKeyDown(KEY_LEFT_SHIFT)) {
            //         Brush(SimConfig::LARGE_BRUSH_SIZE, WATER);
            //     } else if (IsKeyDown(KEY_Z)) {
            //         Brush(SimConfig::DEFAULT_BRUSH_SIZE, SMOKE);
            //     } else {
            //         Brush(SimConfig::DEFAULT_BRUSH_SIZE, SAND);
            //     }
            // }

            // if (IsMouseButtonDown(MOUSE_RIGHT_BUTTON)) {
            //     if (IsKeyDown(KEY_LEFT_SHIFT)) {
            //         Brush(SimConfig::DEFAULT_BRUSH_SIZE * 2, VOID);
            //     } else {
            //         Brush(SimConfig::DEFAULT_BRUSH_SIZE, STONE);
            //     }
            // }
        }
    }

    if (IsMouseButtonDown(MOUSE_RIGHT_BUTTON)) {
        Brush(SimConfig::DEFAULT_BRUSH_SIZE, VOID);
    }

    // Handle special commands
    if (IsKeyPressed(KEY_C)) {
        clearAll();
    }

    if (IsKeyPressed(KEY_B)) {
        makeBorder();
    }
}

// ReSharper disable once CppMemberFunctionMayBeConst
void WorldGrid::draw()
{
    UpdateTexture(worldTexture, pixels);
    // DrawTexture(worldTexture, 0, 0, WHITE);
    DrawTextureEx(worldTexture, (Vector2){ 0, 0 }, 0.0f, SimConfig::SCALE,
                  WHITE); // Draw a Texture2D with extended parameters
    // Draw each element to the screen
    // for (int i = 0; i < SimConfig::GRID_WIDTH; i++) {
    //     for (int j = 0; j < SimConfig::GRID_HEIGHT; j++) {
    //         Color color = grid[i][j]->getColor();
    //         DrawPixel(i, j, color);
    //         // DrawRectangle(i * SimConfig::SCALE, j * SimConfig::SCALE,
    //         //               SimConfig::SCALE, SimConfig::SCALE, color);
    //     }
    // }
}

void WorldGrid::stepAll()
{
    // Simulate one step for each element
    for (int i = 0; i < SimConfig::GRID_WIDTH; i++) {
        for (int j = SimConfig::GRID_HEIGHT - 1; j >= 0; j--) {
            grid[i][j]->Update(pixels);
        }
    }

    // Reset the stepped flag for all elements
    for (int i = 0; i < SimConfig::GRID_WIDTH; i++) {
        for (int j = SimConfig::GRID_HEIGHT - 1; j >= 0; j--) {
            grid[i][j]->stepped = false;
        }
    }
}

void WorldGrid::clearAll()
{
    // Replace all non-void elements with void elements
    for (int i = 0; i < SimConfig::GRID_WIDTH; i++) {
        for (int j = 0; j < SimConfig::GRID_HEIGHT; j++) {
            if (grid[i][j]->getType() != VOID) {
                delete grid[i][j];
                grid[i][j] = new Void(i, j, grid);
            }
        }
    }
}

void WorldGrid::makeBorder()
{
    // Create a border of stone elements around the grid
    for (int i = 0; i < SimConfig::GRID_WIDTH; i++) {
        for (int j = 0; j < SimConfig::GRID_HEIGHT; j++) {
            if (i <= 1 || i >= SimConfig::GRID_WIDTH - 2 || j <= 1 ||
                j >= SimConfig::GRID_HEIGHT - 2) {
                if (grid[i][j]->getType() != STONE) {
                    delete grid[i][j];
                    grid[i][j] = new Stone(i, j, grid);
                }
            }
        }
    }
}
