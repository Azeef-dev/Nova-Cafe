#include "raylib.h"
#include <vector>
#include <string>

// Ek Task ka structure
struct Task {
    std::string title;
    bool isCompleted;
};

int main() {
    // 1. Window Configuration
    const int screenWidth = 850;
    const int screenHeight = 600;
    
    // Smooth graphics ke liye flags
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(screenWidth, screenHeight, "PulsePad - Modern C++ Workspace");

    // 2. Poppins Font Load Karein
    // Ensure karein ke assets folder me font majood ho
    Font poppins = LoadFontEx("assets/Poppins-Regular.ttf", 32, 0, 250);
    SetTextureFilter(poppins.texture, TEXTURE_FILTER_BILINEAR);

    // 3. UI Color Palette (Modern Dark Slate Theme)
    Color bgDark      = { 24, 24, 37, 255 };    // Deep background
    Color cardBg      = { 30, 30, 46, 255 };    // Card background
    Color accentColor = { 137, 180, 250, 255 }; // Pastel Blue Accent
    Color textLight   = { 205, 214, 244, 255 }; // Bright text
    Color textDim     = { 108, 112, 134, 255 }; // Subtitle text
    Color greenDone   = { 166, 227, 161, 255 }; // Completed Task Color

    // Sample Data
    std::vector<Task> tasks = {
        {"C++ ka pehla software build karna", true},
        {"Poppins font UI me integrate karna", true},
        {"Next big project plan karna", false},
        {"Portfolio website update karna", false}
    };

    SetTargetFPS(60);

    // Main App Loop
    while (!WindowShouldClose()) {
        Vector2 mousePos = GetMousePosition();

        // --- Interaction Logic ---
        // Click check for tasks
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            for (size_t i = 0; i < tasks.size(); i++) {
                Rectangle checkRect = { 70, (float)(215 + i * 55), 24, 24 };
                if (CheckCollisionPointRec(mousePos, checkRect)) {
                    tasks[i].isCompleted = !tasks[i].isCompleted;
                }
            }
        }

        // --- Render UI ---
        BeginDrawing();
        ClearBackground(bgDark);

        // Header Section
        DrawTextEx(poppins, "PulsePad.", (Vector2){ 50, 40 }, 32, 1, accentColor);
        DrawTextEx(poppins, "Minimalist C++ Task & Productivity Dashboard", (Vector2){ 50, 80 }, 16, 1, textDim);

        // Top Status Card
        Rectangle topCard = { 50, 120, 750, 60 };
        DrawRectangleRounded(topCard, 0.2f, 10, cardBg);
        DrawTextEx(poppins, "Daily Progress", (Vector2){ 70, 138 }, 18, 1, textLight);
        
        // Progress Text
        int doneCount = 0;
        for (const auto& t : tasks) if (t.isCompleted) doneCount++;
        std::string progressStr = std::to_string(doneCount) + " / " + std::to_string(tasks.size()) + " Completed";
        DrawTextEx(poppins, progressStr.c_str(), (Vector2){ 620, 138 }, 16, 1, accentColor);

        // Task List Container
        Rectangle listCard = { 50, 195, 750, 350 };
        DrawRectangleRounded(listCard, 0.08f, 10, cardBg);

        // Draw Tasks
        for (size_t i = 0; i < tasks.size(); i++) {
            float yPos = 215 + i * 55;
            Rectangle checkRect = { 70, yPos, 24, 24 };
            bool isHovered = CheckCollisionPointRec(mousePos, checkRect);

            // Checkbox draw
            if (tasks[i].isCompleted) {
                DrawRectangleRounded(checkRect, 0.3f, 4, greenDone);
                DrawTextEx(poppins, "v", (Vector2){ 77, yPos + 2 }, 16, 1, bgDark);
            } else {
                DrawRectangleRoundedLines(checkRect, 0.3f, 4, 2.0f, isHovered ? accentColor : textDim);
            }

            // Task Title
            Color titleColor = tasks[i].isCompleted ? textDim : textLight;
            DrawTextEx(poppins, tasks[i].title.c_str(), (Vector2){ 110, yPos + 2 }, 18, 1, titleColor);

            // Divider Line
            if (i < tasks.size() - 1) {
                DrawLine(70, yPos + 45, 760, yPos + 45, (Color){ 49, 50, 68, 255 });
            }
        }

        // Footer Note
        DrawTextEx(poppins, "Tip: Click on any checkbox to toggle completion status.", (Vector2){ 50, 560 }, 14, 1, textDim);

        EndDrawing();
    }

    // 4. Memory Clean Karein
    UnloadFont(poppins);
    CloseWindow();

    return 0;
}