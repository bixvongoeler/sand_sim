#include "Config.h"
#include "WorldGrid.h"
#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#define RAYGUI_NO_ICONS
#include "raygui.cpp"

constexpr int NUM_TOGGLES = 5;

constexpr float MARGIN = SimConfig::GUI_SCALE;
constexpr float TOGGLE_WIDTH = SimConfig::GUI_SCALE * 16;
constexpr float TOGGLE_HEIGHT = SimConfig::GUI_SCALE * 8;
Rectangle ToolBox = (Rectangle){ MARGIN, MARGIN, TOGGLE_WIDTH, TOGGLE_HEIGHT };
Rectangle ToolNumTextBox = (Rectangle){ 3 * MARGIN + (MARGIN / 2), MARGIN * 7,
                                        TOGGLE_WIDTH *NUM_TOGGLES + MARGIN, MARGIN * 10 };
const char *ToolNumText = "1           2          3          4           5          ";

constexpr float TOOLBOX_WIDTH = NUM_TOGGLES * TOGGLE_WIDTH + (NUM_TOGGLES - 1) * MARGIN;
constexpr float SLIDER_W = SimConfig::GUI_SCALE * 90;
constexpr float SLIDER_H = SimConfig::GUI_SCALE * 8;
constexpr float SLIDER_X = TOOLBOX_WIDTH + 4 * MARGIN + (MARGIN / 2);
Rectangle SliderBox = (Rectangle){ SLIDER_X, MARGIN, SLIDER_W, SLIDER_H };
const char *SliderText = "Tool Size: 8";

constexpr int fpsPosY = MARGIN + (TOGGLE_HEIGHT / 6);
constexpr int fpsRectY = MARGIN;
constexpr int fpsRectX = SimConfig::WINDOW_WIDTH - TOGGLE_WIDTH - MARGIN;

void MyDrawFPS()
{
    Color color = LIME; // Good FPS
    const int fps = GetFPS();

    const char *fpsText = TextFormat("%2i", fps);
    const int fpsTextWidth =
        MeasureText(fpsText, static_cast<int>(6 * SimConfig::GUI_SCALE));
    const int fpsPosX = fpsRectX + TOGGLE_WIDTH / 2 - (fpsTextWidth / 2);

    if ((fps < 30) && (fps >= 15))
        color = ORANGE; // Warning FPS
    else if (fps < 15)
        color = RED; // Low FPS
    DrawRectangle(fpsRectX, fpsRectY, TOGGLE_WIDTH, TOGGLE_HEIGHT,
                  (Color){ 51, 51, 51, 255 });
    DrawText(fpsText, fpsPosX, fpsPosY, 6 * SimConfig::GUI_SCALE, color);
}

/**
 * @brief Entry point for the sand simulation application
 *
 * This simulation demonstrates different types of particles (sand, water,
 * stone, gas) interacting in a 2D grid. The simulation runs at a fixed timestep
 * but rendering can occur at a higher framerate for smoother visuals.
 *
 * Controls:
 * - Left Mouse Button: Place sand (hold Z for smoke, hold SHIFT for water)
 * - Right Mouse Button: Place stone (hold SHIFT to erase)
 * - P: Pause/resume simulation
 * - C: Clear all elements
 * - B: Create stone border
 *
 * @return int Exit code
 */
int main()
{
    // Initialize window with the configured dimensions
    InitWindow(SimConfig::WINDOW_WIDTH, SimConfig::WINDOW_HEIGHT, "sand_sim");
    // Set target FPS and timing constants
    SetTargetFPS(SimConfig::TARGET_FPS);
    constexpr double STEP_TIME = SimConfig::STEP_TIME;

    // Now that the window is initialized, we can measure text
    // These will be calculated after window initialization
    const int SLIDER_TEXT_WIDTH =
        MeasureText(SliderText, static_cast<int>(4 * SimConfig::GUI_SCALE));
    const float SLIDER_TEXT_X = SLIDER_X + (SLIDER_W / 2) - (SLIDER_TEXT_WIDTH / 2);
    constexpr float SLIDER_TEXT_Y = MARGIN + (SLIDER_H / 4);

    // Initialize timing variables
    double lastStepTime = GetTime();
    double lastPauseTime = GetTime();
    bool paused = false;

    int toolstate = TOOL_SAND;
    float toolsize = 8.0f;
    GuiSetStyle(DEFAULT, TEXT_SIZE, 4 * SimConfig::GUI_SCALE);
    GuiSetStyle(SLIDER, TEXT_COLOR_NORMAL, 0xffffffd0);
    GuiSetStyle(SLIDER, TEXT_COLOR_PRESSED, 0xaaaaaad0);
    GuiSetStyle(SLIDER, TEXT_COLOR_FOCUSED, 0x666666d0);
    GuiSetStyle(SLIDER, SLIDER_PADDING, 0);

    GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xffffffd0);
    GuiSetStyle(DEFAULT, TEXT_COLOR_PRESSED, 0xffffffd0);
    GuiSetStyle(DEFAULT, TEXT_COLOR_FOCUSED, 0xccccccd0);

    GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, 0x333333ff);
    GuiSetStyle(DEFAULT, BORDER_COLOR_PRESSED, 0xffffffff);
    GuiSetStyle(DEFAULT, BORDER_COLOR_FOCUSED, 0xffffff77);
    GuiSetStyle(SLIDER, BORDER_COLOR_PRESSED, 0x333333ff);
    GuiSetStyle(SLIDER, BORDER_COLOR_FOCUSED, 0x333333ff);
    GuiSetStyle(SLIDER, BASE_COLOR_NORMAL, 0xAAAAAAff);
    GuiSetStyle(SLIDER, BASE_COLOR_FOCUSED, 0xAAAAAAff);
    GuiSetStyle(SLIDER, BASE_COLOR_PRESSED, 0x555555ef);

    GuiSetStyle(DEFAULT, BORDER_WIDTH, 4);
    GuiSetStyle(TOGGLE, GROUP_PADDING, 4);

    Image bg_img =
        LoadImage("../imgs/zen.png"); // Load image from file into CPU memory (RAM)
    ImageColorBrightness(&bg_img, -20);
    ImageBlurGaussian(&bg_img, 2);
    ImageColorContrast(&bg_img, 6.0);
    ImageDither(&bg_img, 4, 4, 4, 4);
    ImageDither(&bg_img, 4, 4, 4, 4);
    ImageDither(&bg_img, 4, 4, 4, 4);
    ImageResizeNN(&bg_img, SimConfig::WINDOW_WIDTH / SimConfig::SCALE,
                  SimConfig::WINDOW_HEIGHT / SimConfig::SCALE);
    ImageColorContrast(&bg_img, 1.5);
    // ImageDither(&bg_img, 4, 4, 4, 4);
    Texture bg_texture = LoadTextureFromImage(bg_img);

    // Create the grid simulation
    WorldGrid worldGrid;

    int currSteps = 0;
    // Main game loop
    while (!WindowShouldClose()) {
        const double currentTime = GetTime();

        // Step simulation at fixed intervals when not paused
        if (currentTime - lastStepTime >= STEP_TIME && !paused) {
            worldGrid.stepAll();
            lastStepTime = currentTime;
            currSteps++;
        }

        if (IsKeyPressed(KEY_ONE)) {
            toolstate = TOOL_SAND;
        } else if (IsKeyPressed(KEY_TWO)) {
            toolstate = TOOL_STONE;
        } else if (IsKeyPressed(KEY_THREE)) {
            toolstate = TOOL_WATER;
        } else if (IsKeyPressed(KEY_FOUR)) {
            toolstate = TOOL_SMOKE;
        } else if (IsKeyPressed(KEY_FIVE)) {
            toolstate = TOOL_ERASE;
        }

        // Process user input every frame
        worldGrid.update(toolstate, toolsize);

        // Handle pause toggle with debounce
        if (IsKeyPressed(KEY_P) && currentTime - lastPauseTime >= 0.25) {
            paused = !paused;
            lastPauseTime = currentTime;
        }

        // Render the current state
        BeginDrawing();
        ClearBackground(WHITE);
        // DrawTexture(bg_texture, 0, 0, WHITE);
        DrawTextureEx(bg_texture, (Vector2){ 0, 0 }, 0.0f, SimConfig::SCALE,
                      (Color){ 191, 159, 128, 200 });
        DrawRectangle(0, 0, SimConfig::WINDOW_WIDTH, SimConfig::WINDOW_HEIGHT,
                      (Color){ 0, 0, 0, 100 });

        worldGrid.draw();

        // Display FPS counter
        // DrawFPS(GetScreenWidth() - 90, MARGIN);
        MyDrawFPS();

        // Display GUI
        // GuiSetStyle(DEFAULT, TEXT_SIZE, 4 * SimConfig::GUI_SCALE);
        GuiToggleGroup(ToolBox, "Sand;Stone;Water;Gas;Erase", &toolstate);
        GuiDrawText(ToolNumText, ToolNumTextBox, TEXT_ALIGN_CENTER,
                    (Color){ 0, 159, 48, 100 });

        GuiSlider(SliderBox, "-", "+", &toolsize, 4.0f, 24.0f);
        // GuiSetStyle(DEFAULT, TEXT_SIZE, 4 * SimConfig::GUI_SCALE);
        DrawText(TextFormat("Tool Size: %d", static_cast<int>(toolsize)), SLIDER_TEXT_X,
                 SLIDER_TEXT_Y, 4 * SimConfig::GUI_SCALE, BLACK);
        // GuiDrawText(SliderText, SliderTextBox, TEXT_ALIGN_CENTER, BLACK);

        // Display pause indicator if paused
        if (paused) {
            DrawText("PAUSED", 10, 10, 20, RED);
        }
        EndDrawing();
    }

    // Clean up resources
    CloseWindow();
    return 0;
}
