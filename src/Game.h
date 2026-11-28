#pragma once

#include "Snake.h"
#include "Goal.h"
#include <SFML/Audio.hpp>
#include <deque>

class Game
{
public:
    static constexpr unsigned int s_screenWidth = 800;
    static constexpr unsigned int s_screenHeight = 600;

    Game();

    void HandleKey(sf::Keyboard::Key key);
    void Update(float dt);
    void Render(sf::RenderTarget& target);

private:
    void NewGame();
    void UpdateSnake(float dt);
    void AddScore();
    // Big title and up to two lines of text in the middle of the board
    void ShowMessage(const sf::String& title, const sf::String& line, const sf::String& secondLine = "");

    std::mt19937 m_random;

    // Game entities
    Board m_board;
    Snake m_snake;
    Goal m_goal;

    // Interface
    sf::Font m_font;
    sf::Text m_scoreText{ m_font };
    sf::Text m_titleText{ m_font };
    sf::Text m_lineText{ m_font };
    sf::Text m_secondLineText{ m_font };
    sf::RectangleShape m_dimmer;  // Darkens the board behind the title and game over text
    static constexpr unsigned int s_textSize = 16;
    static constexpr unsigned int s_titleSize = 48;

    // Snake movement
    sf::Vector2i m_deltaPos = { 1, 0 };  // Direction of the last step
    // Turns pressed but not made yet, one per step, so two quick presses
    // make a U-turn instead of the second one overriding the first.
    std::deque<sf::Vector2i> m_turns;
    static constexpr std::size_t s_maxQueuedTurns = 2;
    // Seconds per step: each piece of food makes the snake a little faster.
    static constexpr float s_startMovePeriod = 0.3f;
    static constexpr float s_minMovePeriod = 0.09f;
    static constexpr float s_movePeriodStep = 0.01f;
    float m_snakeMovePeriod = s_startMovePeriod;
    float m_snakeMoveTimer = 0.0f;

    // Game variables
    bool m_gameOver = false;
    bool m_gameStart = false;
    int m_score = 0;

    // Audio. Each sound has its own buffer, loaded once.
    sf::SoundBuffer m_deathBuffer;
    sf::SoundBuffer m_growBuffer;
    sf::Sound m_deathSound{ m_deathBuffer };
    sf::Sound m_growSound{ m_growBuffer };
};
