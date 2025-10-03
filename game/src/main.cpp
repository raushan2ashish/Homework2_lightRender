#include "raylib.h"
#include "raymath.h"
#include <cstdlib>

inline float Random(float min, float max)
{
    return min + (rand() / ((float)RAND_MAX / (max - min)));
}

constexpr float SCREEN_WIDTH = 1200.0f;
constexpr float SCREEN_HEIGHT = 800.0f;
constexpr Vector2 CENTER{ SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f };

// Ball can move half the screen width per-second
constexpr float BALL_SPEED = SCREEN_WIDTH * 0.5f;
constexpr float BALL_SIZE = 40.0f;


float Current_BallSpeed = BALL_SPEED; //used this to control ball speed, the extra feature is - every successful hit, the ball increase speed multiplied by 1.1f. used thi in line 167

// Paddles can move half the screen height per-second
constexpr float PADDLE_SPEED = SCREEN_HEIGHT * 0.5f;
constexpr float PADDLE_WIDTH = 40.0f;
constexpr float PADDLE_HEIGHT = 80.0f;

constexpr int maxScore = 5; // the maximum score to win the game

struct Box
{
    float xMin;
    float xMax;
    float yMin;
    float yMax;
};

bool BoxOverlap(Box box1, Box box2)
{
    bool x = box1.xMax >= box2.xMin && box1.xMin <= box2.xMax;
    bool y = box1.yMax >= box2.yMin && box1.yMin <= box2.yMax;
    return x && y;
}

Rectangle BoxToRec(Box box)
{
    Rectangle rec;
    rec.x = box.xMin;
    rec.y = box.yMin;
    rec.width = box.xMax - box.xMin;
    rec.height = box.yMax - box.yMin;
    return rec;
}

Box BallBox(Vector2 position)
{
    Box box;
    box.xMin = position.x - BALL_SIZE * 0.5f;
    box.xMax = position.x + BALL_SIZE * 0.5f;
    box.yMin = position.y - BALL_SIZE * 0.5f;
    box.yMax = position.y + BALL_SIZE * 0.5f;
    return box;
}

Box PaddleBox(Vector2 position)
{
    Box box;
    box.xMin = position.x - PADDLE_WIDTH * 0.5f;
    box.xMax = position.x + PADDLE_WIDTH * 0.5f;
    box.yMin = position.y - PADDLE_HEIGHT * 0.5f;
    box.yMax = position.y + PADDLE_HEIGHT * 0.5f;
    return box;
}

void ResetBall(Vector2& position, Vector2& direction)
{
    position = CENTER;
    direction.x = rand() % 2 == 0 ? -1.0f : 1.0f; 

    direction.y = 0.0f;
	direction = Vector2Rotate(direction, Random(0.0f, 80.0f) * DEG2RAD); //decreased the angle to stop shooting vertically
}

void DrawBall(Vector2 position, Color color)
{
    Box ballBox = BallBox(position);
    DrawRectangleRec(BoxToRec(ballBox), color);
}

void DrawPaddle(Vector2 position, Color color)
{
    Box paddleBox = PaddleBox(position);
    DrawRectangleRec(BoxToRec(paddleBox), color);
}

int main()
{
    Vector2 ballPosition;
    Vector2 ballDirection;
    ResetBall(ballPosition, ballDirection);

    Vector2 paddle1Position, paddle2Position;
    paddle1Position.x = SCREEN_WIDTH * 0.05f;
    paddle2Position.x = SCREEN_WIDTH * 0.95f;
    paddle1Position.y = paddle2Position.y = CENTER.y;

    int testScore1 = 0;
    int testScore2 = 0;
	bool gameEnd = false; // this can be done with enum state as well but keeping it simple for now

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pong");
    InitAudioDevice();
    SetTargetFPS(60);
    Music music = LoadMusicStream("resources/country.mp3");
	PlayMusicStream(music);

    while (!WindowShouldClose())
    {
        if (gameEnd == false)
        {
            float dt = GetFrameTime();
            float ballDelta = Current_BallSpeed * dt;
            float paddleDelta = PADDLE_SPEED * dt;

            // Move paddle with key input
            if (IsKeyDown(KEY_W))
                paddle1Position.y -= paddleDelta;
            if (IsKeyDown(KEY_S))
                paddle1Position.y += paddleDelta;

            // Removed mirror movement for second paddle, now can be controlled with Arrow_UP and Arrow_Down
            if (IsKeyDown(KEY_UP))
                paddle2Position.y -= paddleDelta;
            if (IsKeyDown(KEY_DOWN))
                paddle2Position.y += paddleDelta;


            float phh = PADDLE_HEIGHT * 0.5f;
            paddle1Position.y = Clamp(paddle1Position.y, phh, SCREEN_HEIGHT - phh);
            paddle2Position.y = Clamp(paddle2Position.y, phh, SCREEN_HEIGHT - phh);

            // Change the ball's direction on-collision
            Vector2 ballPositionNext = ballPosition + ballDirection * ballDelta;
            Box ballBox = BallBox(ballPositionNext);
            Box paddle1Box = PaddleBox(paddle1Position);
            Box paddle2Box = PaddleBox(paddle2Position);

            // TODO -- increment the scoring player's score after they've touched the ball and the ball goes too far right/left
            //testScore++;




            if (ballBox.xMin < 0.0f || ballBox.xMax > SCREEN_WIDTH)
            {
                ballDirection.x *= -1.0f;
                PlaySound(LoadSound("resources/loose.wav"));//play music when ball hit
            }
            if (ballBox.yMin < 0.0f || ballBox.yMax > SCREEN_HEIGHT)
            {
                ballDirection.y *= -1.0f;
                PlaySound(LoadSound("resources/wallhit.wav"));//play music when ball hit
            }
            if (BoxOverlap(ballBox, paddle1Box) || BoxOverlap(ballBox, paddle2Box))
            {
                
                ballDirection.x *= -1.0f;
                PlaySound(LoadSound("resources/hit.wav"));//play music when ball hit
                Current_BallSpeed *= 1.1f;
            }

            // Reset ball if it goes off-screen and increase player score
            if (ballBox.xMax > SCREEN_WIDTH)
            {
                testScore1++;
                ballPosition = CENTER;
                paddle1Position.y = CENTER.y;
                paddle2Position.y = CENTER.y;
                ResetBall(ballPosition, ballDirection);
                Current_BallSpeed = BALL_SPEED;

            }
            // Reset ball if it goes off-screen and increase player score
            if (ballBox.xMin < 0.0f)
            {
                testScore2++;
                ballPosition = CENTER;
                paddle1Position.y = CENTER.y;
                paddle2Position.y = CENTER.y;
                ResetBall(ballPosition, ballDirection);
                Current_BallSpeed = BALL_SPEED;
            }

            // Update ball position after collision resolution, then render
            ballPosition = ballPosition + ballDirection * ballDelta;








            BeginDrawing();
            ClearBackground(BLACK);
            DrawBall(ballPosition, WHITE);
            DrawPaddle(paddle1Position, WHITE);
            DrawPaddle(paddle2Position, WHITE);

            // Text format requires you to put a '%i' wherever you want an integer, then add said integer after the comma
            const char* testScoreText1 = TextFormat("Player 1 Score: %i ", testScore1); //Scoring for player 1
            const char* testScoreText2 = TextFormat("Player 2 Score: %i ", testScore2); //Scoring for player 2

            // We can measure our text for more exact positioning. This puts our score in the center of our screen!
            DrawText(testScoreText1, SCREEN_WIDTH * 0.2f - MeasureText(testScoreText1, 20) * 0.5f, 50, 20, BLUE); // adjusted the position of Score text for player 1
            DrawText(testScoreText2, SCREEN_WIDTH * 0.8f - MeasureText(testScoreText2, 20) * 0.5f, 50, 20, RED); // adjusted the position of Score text for player 2

            EndDrawing();
        }


            // Win loose conditions
            if (testScore1 >= maxScore)
            {
                //Player 1 wins
                BeginDrawing();
                ClearBackground(BLACK);
                DrawText("Player 1 Wins!", SCREEN_WIDTH * 0.5f - MeasureText("Player 1 Wins!", 40) * 0.5f, SCREEN_HEIGHT * 0.5f - 20, 40, GREEN);
                DrawText("Press 'R' to Replay || Press 'Q' to Quit", SCREEN_WIDTH * 0.5f - MeasureText("Press 'R' to Replay || Press 'Q' to Quit", 20) * 0.5f, SCREEN_HEIGHT * 0.7f - 20, 20, RED);
                EndDrawing();
				gameEnd = true;
                //break; // Exit the game loop
            }
            if (testScore2 >= maxScore)
            {
                //Player 2 wins
                BeginDrawing();
                ClearBackground(BLACK);
                DrawText("Player 2 Wins!", SCREEN_WIDTH * 0.5f - MeasureText("Player 2 Wins!", 40) * 0.5f, SCREEN_HEIGHT * 0.5f - 20, 40, GREEN);
                DrawText("Press 'R' to Replay || Press 'Q' to Quit", SCREEN_WIDTH * 0.5f - MeasureText("Press 'R' to Replay || Press 'Q' to Quit", 20) * 0.5f, SCREEN_HEIGHT * 0.7f - 20, 20, RED);
                EndDrawing();
				gameEnd = true;
                //break; // Exit the game loop



            }

            if (gameEnd == true)
            {
                if (IsKeyPressed(KEY_R)) // Press 'R' to restart the game
                {
                    gameEnd = false;
                    testScore1 = 0;
                    testScore2 = 0;
                    ballPosition = CENTER;
                    paddle1Position.y = CENTER.y;
                    paddle2Position.y = CENTER.y;
					ResetBall(ballPosition, ballDirection);   
                }
                else if (IsKeyPressed(KEY_Q)) // Press 'Q' to quit the game
                {
                    break; // Exit 
				}
            }
        
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;

    //•	Feature of your choice, ball will increase speed(multiplied by 1.1f). This feature will increase difficuily. if it hits the left or right wall then ball speed will reset to normal.
}
