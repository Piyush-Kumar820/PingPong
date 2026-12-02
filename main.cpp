#include <raylib.h>
#include<raymath.h>
#include <cmath>

int playerScore = 0;
int cpuScore = 0;
Color Green = Color{38, 185, 154, 255};
Color Dark_green = Color{20, 160, 133, 255};
Color Light_green = Color{129, 204, 184, 255};
Color Yellow = Color{243, 213, 91, 255};

class Ball
{ // Class for the ball in the game
public:
    float x, y;
    float speed_x, speed_y;
    int radius;
    static constexpr float SPEED = 600.0f;
    static constexpr float MAX_BOUNCE_ANGLE = 45.0f;

    void Draw()
    {
        DrawCircle(x, y, radius, Yellow);
    }

    void Update(float dt)
    {
        x += speed_x * dt;
        y += speed_y * dt;

        if ((speed_y > 0 && (y + radius >= GetScreenHeight())))
        {
            y = GetScreenHeight() - radius;
            speed_y *= -1;
        }
        if ((speed_y < 0 && (y - radius <= 0)))
        {
            y = radius;
            speed_y *= -1;
        }
        if (x + radius >= GetScreenWidth())
        { // Cpu wins a point
            cpuScore++;
            resetball();
        }
        if (x - radius <= 0)
        { // Player wins a point
            playerScore++;
            resetball();
        }
    }

    void resetball()
    {
        x = GetScreenWidth() / 2.0f;
        y = GetScreenHeight() / 2.0f;

        float angle = GetRandomValue(15, 45) * DEG2RAD;

        int directionX = GetRandomValue(0, 1) ? 1 : -1;
        int directionY = GetRandomValue(0, 1) ? 1 : -1;

        speed_x = directionX * SPEED * std::cos(angle);
        speed_y = directionY * SPEED * std::sin(angle);
    }

    float getOffset(float centre, float paddleHeight){
        float distance = y - centre;
        float offset = distance / (paddleHeight / 2);
        return offset;
    }

    void setVelocity(float angle, bool moveRight)
    {
        float angleRadians = angle * DEG2RAD;

        speed_x = SPEED * std::cos(angleRadians);
        speed_y = SPEED * std::sin(angleRadians);

        if (!moveRight)
        {
            speed_x *= -1;
        }
    }

};

// Paddle class
class Paddle
{
protected:
    void LimitMovement()
    {
        if (y <= 0)
        {
            y = 0;
        }
        if (y + height >= GetScreenHeight())
        {
            y = GetScreenHeight() - height;
        }
    }

public:
    float x, y;
    float width, height;
    float speed;
    float centre;

    void Draw()
    {
        DrawRectangleRounded(Rectangle{x, y, width, height}, 0.8, 0, WHITE);
    }

    void update(float dt)
    {
        if (IsKeyDown(KEY_UP))
        {
            y -= speed * dt;
        }
        if (IsKeyDown(KEY_DOWN))
        {
            y += speed * dt;
        }

        LimitMovement();
    }
};

class CPUPaddle : public Paddle
{
public:

    void update(float ballY, float dt)
    {
        float distance = ballY - (y + height / 2.0f);

        float maxMovement = speed * dt;

        y += Clamp(distance, -maxMovement, maxMovement);

        LimitMovement();
    }
};

Paddle rightPaddle;
CPUPaddle leftPaddle;

Ball ball; // Instance of the class Ball

int main()
{
    const int screenWidth = 1280;
    const int screenHeight = 800;

    // Ball
    ball.x = screenWidth / 2;
    ball.y = screenHeight / 2;
    float initialAngle = 45.0f * DEG2RAD;
    ball.speed_x = Ball::SPEED * std::cos(initialAngle);
    ball.speed_y = Ball::SPEED * std::sin(initialAngle);
    ball.radius = 20;

    // left Paddle initialization
    leftPaddle.width = 25;
    leftPaddle.height = 120;
    leftPaddle.x = 10;
    leftPaddle.y = screenHeight / 2 - (leftPaddle.height / 2);
    leftPaddle.speed = 360; // 360 pixels per second

    // right paddle initialization
    rightPaddle.width = 25;
    rightPaddle.height = 120;
    rightPaddle.x = screenWidth - rightPaddle.width - 10;
    rightPaddle.y = screenHeight / 2 - (rightPaddle.height / 2);
    rightPaddle.speed = 360; // 360 pixels per second
    


    InitWindow(screenWidth, screenHeight, "Pong Game");
    SetTargetFPS(60); // This makes sure each computer runs on the same speed.
    // 7 pixels × 60 frames = 420 pixels per second

    // Game loop
    while (!WindowShouldClose())
    {                              // Updating positions of the ball and paddles
        float dt = GetFrameTime(); // Here as it measure the time between frames, so it can work only when the window is open, so it is inside the game loop.
        ball.Update(dt);
        rightPaddle.update(dt);
        leftPaddle.update(ball.y, dt);

        //Centre calculation
        leftPaddle.centre = leftPaddle.y + leftPaddle.height / 2;
        rightPaddle.centre = rightPaddle.y + rightPaddle.height / 2;
        

        // Checking Collisions
        // Right paddle collision
        if (ball.speed_x > 0 &&CheckCollisionCircleRec(Vector2{ball.x, ball.y},ball.radius,Rectangle{rightPaddle.x, rightPaddle.y, rightPaddle.width, rightPaddle.height}))
        {
            // Correct the ball's position
            ball.x = rightPaddle.x - ball.radius;

            // Calculate the normalized collision offset
            float offset = Clamp(ball.getOffset(rightPaddle.centre, rightPaddle.height),-1.0f, 1.0f);

            // Redirect the ball towards the left
            ball.setVelocity(offset * Ball::MAX_BOUNCE_ANGLE, false);
        }
        if (ball.speed_x < 0 && CheckCollisionCircleRec(Vector2{ball.x, ball.y},ball.radius, Rectangle{leftPaddle.x, leftPaddle.y,leftPaddle.width, leftPaddle.height}))
        {
            // Correct the ball's position
            ball.x = leftPaddle.x + leftPaddle.width + ball.radius;

            // Calculate the normalized collision offset
            float offset = Clamp(ball.getOffset(leftPaddle.centre, leftPaddle.height),-1.0f, 1.0f);

            // Redirect the ball towards the right
            ball.setVelocity(offset * Ball::MAX_BOUNCE_ANGLE, true);
        }

        
        // Drawing logic
        BeginDrawing();
        ClearBackground(Dark_green);
        DrawRectangle(screenWidth / 2, 0, screenWidth / 2, screenHeight, Green);
        DrawCircle(screenWidth / 2, screenHeight / 2, 150, Light_green);
        ball.Draw();                                                                      // Draw the ball
        leftPaddle.Draw();                                                                // Draw the left paddle
        rightPaddle.Draw();                                                               // Draw the right paddle
        DrawLine(screenWidth / 2, 0, screenWidth / 2, screenHeight, WHITE);               // Middle line
        DrawText(TextFormat("%i", cpuScore), screenWidth / 4 - 20, 20, 80, WHITE);        // Draw CPU score
        DrawText(TextFormat("%i", playerScore), 3 * screenWidth / 4 - 20, 20, 80, WHITE); // Draw Player score

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
