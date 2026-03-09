// Snake Game using raylib
// Requirements: raylib (https://www.raylib.com)

#include "raylib.h"
#include <deque>
#include <cstdlib>
#include <ctime>

const int CELL_SIZE = 20;
const int COLS = 30;
const int ROWS = 24;
const int SCREEN_W = CELL_SIZE * COLS;
const int SCREEN_H = CELL_SIZE * ROWS;

enum Direction { UP, DOWN, LEFT, RIGHT };

struct Segment {
    int x, y;
    Segment(int _x = 0, int _y = 0) : x(_x), y(_y) {}
    bool operator==(const Segment& o) const { return x == o.x && y == o.y; }
};

void PlaceFood(Segment& food, const std::deque<Segment>& snake) {
    while (true) {
        int fx = GetRandomValue(0, COLS - 1);
        int fy = GetRandomValue(0, ROWS - 1);
        Segment f(fx, fy);
        bool onSnake = false;
        for (const auto& s : snake)
            if (s == f) { onSnake = true; break; }
        if (!onSnake) { food = f; break; }
    }
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Snake - raylib");
    SetTargetFPS(60);
    srand((unsigned int)time(NULL));

    bool paused = false;
    bool gameOver = false;

    std::deque<Segment> snake;
    snake.push_back(Segment(COLS / 2, ROWS / 2));
    snake.push_back(Segment(COLS / 2 - 1, ROWS / 2));
    snake.push_back(Segment(COLS / 2 - 2, ROWS / 2));
    snake.push_back(Segment(COLS / 2 - 3, ROWS / 2));

    Direction dir = RIGHT;
    float moveTimer = 0.0f;
    float moveInterval = 0.12f;
    int score = 0;

    Segment food;
    PlaceFood(food, snake);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        if (IsKeyPressed(KEY_P)) paused = !paused;

        // Restart on R after game over
        if (gameOver && IsKeyPressed(KEY_R)) {
            snake.clear();
            snake.push_back(Segment(COLS / 2, ROWS / 2));
            snake.push_back(Segment(COLS / 2 - 1, ROWS / 2));
            snake.push_back(Segment(COLS / 2 - 2, ROWS / 2));
            snake.push_back(Segment(COLS / 2 - 3, ROWS / 2));
            dir = RIGHT;
            moveTimer = 0.0f;
            moveInterval = 0.12f;
            score = 0;
            PlaceFood(food, snake);
            gameOver = false;
        }

        if (!paused && !gameOver) {
            if (IsKeyPressed(KEY_UP)    || IsKeyPressed(KEY_W)) if (dir != DOWN)  dir = UP;
            if (IsKeyPressed(KEY_DOWN)  || IsKeyPressed(KEY_S)) if (dir != UP)    dir = DOWN;
            if (IsKeyPressed(KEY_LEFT)  || IsKeyPressed(KEY_A)) if (dir != RIGHT) dir = LEFT;
            if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) if (dir != LEFT)  dir = RIGHT;

            moveTimer += dt;
            if (moveTimer >= moveInterval) {
                moveTimer = 0.0f;

                Segment head = snake.front();
                Segment newHead = head;
                if (dir == UP)    newHead.y -= 1;
                if (dir == DOWN)  newHead.y += 1;
                if (dir == LEFT)  newHead.x -= 1;
                if (dir == RIGHT) newHead.x += 1;

                // Wall collision
                if (newHead.x < 0 || newHead.x >= COLS || newHead.y < 0 || newHead.y >= ROWS) {
                    gameOver = true;
                } else {
                    // Self collision
                    bool hitSelf = false;
                    for (const auto& s : snake)
                        if (s == newHead) { hitSelf = true; break; }
                    if (hitSelf) {
                        gameOver = true;
                    } else {
                        snake.push_front(newHead);
                        if (newHead == food) {
                            score += 10;
                            if (moveInterval > 0.04f) moveInterval *= 0.985f;
                            PlaceFood(food, snake);
                        } else {
                            snake.pop_back();
                        }
                    }
                }
            }
        }

        // Drawing
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Draw grid
        for (int x = 0; x < COLS; x++)
            for (int y = 0; y < ROWS; y++)
                DrawRectangleLines(x * CELL_SIZE, y * CELL_SIZE, CELL_SIZE, CELL_SIZE, LIGHTGRAY);

        // Draw snake
        for (size_t i = 0; i < snake.size(); i++) {
            Color c = (i == 0) ? DARKGREEN : GREEN;
            DrawRectangle(snake[i].x * CELL_SIZE, snake[i].y * CELL_SIZE, CELL_SIZE, CELL_SIZE, c);
        }

        // Draw food
        DrawRectangle(food.x * CELL_SIZE, food.y * CELL_SIZE, CELL_SIZE, CELL_SIZE, RED);

        // Draw score
        DrawText(TextFormat("Score: %d", score), 10, SCREEN_H - 30, 20, DARKGRAY);

        if (paused) {
            DrawText("PAUSED", SCREEN_W / 2 - 60, SCREEN_H / 2 - 20, 40, GRAY);
        }

        if (gameOver) {
            DrawText("GAME OVER", SCREEN_W / 2 - 100, SCREEN_H / 2 - 30, 40, RED);
            DrawText("Press R to restart", SCREEN_W / 2 - 90, SCREEN_H / 2 + 20, 20, DARKGRAY);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
