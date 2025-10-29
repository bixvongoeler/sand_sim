#ifndef CONFIG_H
#define CONFIG_H

#include "raylib.h"

namespace SimConfig
{
// Grid dimensions
constexpr int GRID_WIDTH = 400;
constexpr int GRID_HEIGHT = 300;

// Display settings
constexpr int SCALE = 3;
constexpr int WINDOW_WIDTH = GRID_WIDTH * SCALE;
constexpr int WINDOW_HEIGHT = GRID_HEIGHT * SCALE;
constexpr float GUI_SCALE = 4.0f;

// Simulation settings
constexpr double TARGET_FPS = 144.0;
constexpr double FRAME_TIME = 1.0 / TARGET_FPS;
constexpr double STEP_TIME = 1.0 / 110.0;

// Interaction settings
constexpr int DEFAULT_BRUSH_SIZE = 5;
constexpr int LARGE_BRUSH_SIZE = 8;
constexpr double BRUSH_COOLDOWN = 0.01;

// Physics parameters
namespace Physics
{
constexpr float SAND_INERTIA = 0.001f;
constexpr int WATER_DISPERSION_RATE = 3;
constexpr int SMOKE_SPREAD_FACTOR = 7;
} // namespace Physics

// Color presets
namespace Colors
{
constexpr Color VOID_COLOR = { 17, 17, 18, 0 };
constexpr Color STONE_BASE = { 120, 120, 120, 255 };
} // namespace Colors
} // namespace SimConfig

#endif
