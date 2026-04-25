#include <iostream>
#include <raylib.h>

// Using standard namespace for convenience
using namespace std;

// Colors used in the game
Color Tan = Color{210, 180, 140, 255};
Color BurlyWood = Color{222, 184, 135, 255};
Color Wheat = Color{245, 222, 179, 255};
Color Yellow = Color{243, 213, 91, 255};

// Global variables to track scores
int player_score = 0;
int cpu_score = 0;
// Variable for winning situation
int winning_score = 30;

// Class representing the ball in the game
class Ball {
public:
    float x, y;         // Position of the ball
    int speed_x, speed_y; // Speed of the ball in x and y directions
    int radius;         // Radius of the ball

    // Draw the ball on the screen
    void Draw() {
        // DrawCircle takes x and y position of the center, radius, and color as parameters
        DrawCircle(x, y, radius, Yellow);
    }

    // Update the ball's position and handle collisions with walls and scoring
    void update() {
        x += speed_x;
        y += speed_y;

        // Check for collisions with the top and bottom walls
        if (y + radius >= GetScreenHeight() || y - radius <= 0) {
            speed_y *= -1; // Reverse the vertical direction
        }

        // Check for scoring conditions
        if (x + radius >= GetScreenWidth()) {
            cpu_score++; // CPU scores if ball goes off the right edge
            ResetBall();
        }
        if (x - radius <= 0) {
            player_score++; // Player scores if ball goes off the left edge
            ResetBall();
        }
    }

    // Reset the ball to the center and randomize its direction
    void ResetBall() {
        x = GetScreenWidth() / 2;
        y = GetScreenHeight() / 2;

        int speedchoices[2] = {1, -1};
        speed_x *= speedchoices[GetRandomValue(0, 1)];
        speed_y *= speedchoices[GetRandomValue(0, 1)];
    }
};

// Class representing a paddle (shared by both player and CPU)
class Paddle {
protected:
    // Ensure the paddle stays within screen boundaries
    void limitmovement() {
        if (y <= 0) {
            y = 0;
        }
        if (y + length >= GetScreenHeight()) {
            y = GetScreenHeight() - length;
        }
    }

public:
    float width, length; // Paddle dimensions
    float x, y;          // Paddle position
    int speed;           // Paddle movement speed

    // Draw the paddle on the screen
    void Draw() {
        // DrawRectangleRounded takes a rectangle structure (x, y, width, height), roundness, segment count, and color
        DrawRectangleRounded(Rectangle{x, y, width, length}, 0.8, 0, WHITE);
    }

    // Update the paddle's position based on user input
    void update() {
        if (IsKeyDown(KEY_UP)) {
            y -= speed; // Move paddle up
        }
        if (IsKeyDown(KEY_DOWN)) {
            y += speed; // Move paddle down
        }
        limitmovement();
    }
};

// Class representing the CPU-controlled paddle
class CpuPaddle : public Paddle {
public:
    // Update the paddle's position based on the ball's position
    void update(int ball_y) {
        if (y + length / 2 > ball_y) {
            y -= speed; // Move up to follow the ball
        }
        if (y + length / 2 <= ball_y) {
            y += speed; // Move down to follow the ball
        }
        limitmovement();
    }
};

// Global objects for the ball and paddles
Ball ball;
Paddle player;
CpuPaddle cpu;

int main() {
    cout << "Welcome to Ping Pong!\n"; // Added welcome message

    // Prompt user for winning score
    while (true) {
        cout << "Enter the winning score: ";
        int input;
        cin >> input;

        if (cin.fail()) {
            cin.clear(); // Clear the error flag
            cin.ignore(100, '\n'); // Ignore invalid input
            cout << "Invalid input! Please enter a positive integer.\n";
        } else if (input >= 1) {
            winning_score = input;
            break;
        } else {
            cout << "Invalid score! Enter score again.\n";
        }
    }

    // Screen dimensions
    const int screenWidth = 1280;
    const int screenHeight = 800;

    // Initialize the game window
    InitWindow(screenWidth, screenHeight, "Ping Pong");
    SetTargetFPS(60);

    // Initialize ball properties
    ball.radius = 20;
    ball.x = screenWidth / 2;
    ball.y = screenHeight / 2;
    ball.speed_x = 7;
    ball.speed_y = 7;

    // Initialize player paddle properties
    player.width = 25;
    player.length = 120;
    player.x = screenWidth - player.width - 10;
    player.y = screenHeight / 2 - player.length / 2;
    player.speed = 6;

    // Initialize CPU paddle properties
    cpu.width = 25;
    cpu.length = 120;
    cpu.x = 10;
    cpu.y = screenHeight / 2 - cpu.length / 2;
    cpu.speed = 6;

    // Game loop
    while (true) {
        player_score = 0; // Reset player score
        cpu_score = 0;    // Reset CPU score

        while (!WindowShouldClose()) {
            // Check if either player has won
            if (player_score == winning_score || cpu_score == winning_score) {
                while (true) {
                    BeginDrawing();
                    ClearBackground(BurlyWood);

                    if (player_score == winning_score) {
                        // DrawText takes the text, x, y position, font size, and color as parameters
                        DrawText("Player Wins!", screenWidth / 2 - 200, screenHeight / 2 - 60, 60, WHITE);
                    } else if (cpu_score == winning_score) {
                        DrawText("CPU Wins!", screenWidth / 2 - 200, screenHeight / 2 - 60, 60, WHITE);
                    }

                    DrawText("Press Enter to play again or any other key to exit...", screenWidth / 2 - 300, screenHeight / 2 + 20, 20, WHITE);
                    EndDrawing();

                    if (IsKeyPressed(KEY_ENTER)) {
                        break; // Restart the game
                    }
                    if (GetKeyPressed() != 0 && GetKeyPressed() != KEY_ENTER) {
                        CloseWindow(); // Close the window and exit
                        return 0;
                    }
                }
                break; // Exit the inner game loop to restart
            }

            BeginDrawing();

            // Update game objects
            ball.update();
            player.update();
            cpu.update(ball.y);

            // Check for collisions between ball and paddles
            if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{player.x, player.y, player.width, player.length})) {
                ball.speed_x *= -1; // Reverse horizontal direction
            }
            if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{cpu.x, cpu.y, cpu.width, cpu.length})) {
                ball.speed_x *= -1; // Reverse horizontal direction
            }

            // Draw game objects and UI
            ClearBackground(BurlyWood);
            DrawRectangle(screenWidth / 2, 0, screenWidth / 2, screenHeight, Tan); // DrawRectangle parameters: x, y, width, height, and color
            DrawCircle(screenWidth / 2, screenHeight / 2, 150, Wheat); // DrawCircle parameters: center x, center y, radius, and color
            DrawLine(screenWidth / 2, 0, screenWidth / 2, screenHeight, WHITE); // DrawLine parameters: start x, start y, end x, end y, and color

            ball.Draw();
            cpu.Draw();
            player.Draw();

            DrawText(TextFormat("%i", cpu_score), screenWidth / 4 - 20, 20, 80, WHITE); // DrawText parameters: text, x, y, font size, and color
            DrawText(TextFormat("%i", player_score), 3 * screenWidth / 4 - 20, 20, 80, WHITE);

            EndDrawing();
        }
    }

    // Close the game window
    CloseWindow();
    return 0;
}