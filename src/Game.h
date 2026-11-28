#pragma once

#include "Snake.h"
#include "Goal.h"
#include <deque>
#include <filesystem>

class Game
{
public:
    static constexpr unsigned int s_screenWidth = 800;
    static constexpr unsigned int s_screenHeight = 600;

    Game();

    void HandleKey(sf::Keyboard::Key key);
    void Update(float dt);
    void Render(sf::RenderTarget& target);

    /*User functions here*/
    void UpdateSnake(float dt);
    void AddScore();
    // Big title and a line of text in the middle of the board
    void ShowMessage(const sf::String& title, const sf::String& line);

    void PlaySound(sf::Sound& sound, const std::filesystem::path& fileName);

    /*********************/
private:
    /* User variables here */
    // Basic stuff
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
    sf::RectangleShape m_dimmer;  // Darkens the board behind the title and game over text
    static constexpr unsigned int s_textSize = 16;
    static constexpr unsigned int s_titleSize = 48;

    // Snake movement
    sf::Vector2i m_deltaPos = { 1,0 };  // Direction of the last step
    // Turns pressed but not made yet, one per step, so two quick presses
    // make a U-turn instead of the second one overriding the first.
    std::deque<sf::Vector2i> m_turns;
    static constexpr std::size_t s_maxQueuedTurns = 2;
    float m_snakeMovePeriod = 0.3f;
    float m_snakeMoveTimer = 0.0f;

    // Game variables
    bool m_gameOver = false;
    bool m_gameStart = false;
    int m_score = 0;

    // Audio
    sf::SoundBuffer m_soundBuffer;
    sf::Sound m_deathSound{ m_soundBuffer };
    sf::Sound m_growSound{ m_soundBuffer };
    /***********************/
};
