#include "Game.h"
#include "Resources.h"
#include <cmath>
#include <iostream>

Game::Game()
    :
    m_random{ std::random_device()() },
    m_board{ sf::Vector2f(50.f, 50.0f), sf::Color::Blue, 5 },
    m_snake{ {2, 2} },
    m_goal{ m_random, m_board, m_snake }
{
    // Init font and texts
    if (!m_font.openFromFile(ResourcePath("Fonts/PixelOperator8.ttf")))
    {
        sf::err() << "Error al cargar la fuente, \n";
        sf::err() << "no se pudo abrir el archivo PixelOperator8.ttf\n";
    }
    if (!m_deathBuffer.loadFromFile(ResourcePath("Audio/death.wav")) ||
        !m_growBuffer.loadFromFile(ResourcePath("Audio/grow.wav")))
    {
        sf::err() << "Error al cargar los sonidos\n";
    }

    // Pixel Operator 8 is drawn on an 8 pixel grid: keep it sharp.
    m_font.setSmooth(false);

    // Score, above the board
    m_scoreText.setCharacterSize(s_textSize);
    m_scoreText.setString("Score: " + std::to_string(m_score));
    m_scoreText.setPosition({ 50.0f, 16.0f });

    m_titleText.setCharacterSize(s_titleSize);
    m_lineText.setCharacterSize(s_textSize);
    m_secondLineText.setCharacterSize(s_textSize);

    m_dimmer.setPosition({ 50.0f, 50.0f });
    m_dimmer.setSize({ 700.0f, 500.0f });
    m_dimmer.setFillColor(sf::Color(0, 0, 0, 170));

    ShowMessage("SNAKE", "Press Enter to play", "Arrow keys to move, Esc to quit");
}

void Game::HandleKey(sf::Keyboard::Key key)
{
    // Enter starts the game, and starts a new one after a game over.
    if (!m_gameStart || m_gameOver)
    {
        if (key == sf::Keyboard::Key::Enter)
        {
            NewGame();
        }
        return;
    }

    // Input to control the snake
    sf::Vector2i turn;
    switch (key)
    {
    case sf::Keyboard::Key::Up:    turn = { 0, -1 }; break;
    case sf::Keyboard::Key::Down:  turn = { 0, 1 }; break;
    case sf::Keyboard::Key::Left:  turn = { -1, 0 }; break;
    case sf::Keyboard::Key::Right: turn = { 1, 0 }; break;
    default: return;
    }

    // Compare with the direction the snake will have when this turn is
    // made, not with the last key: otherwise Up then Left while moving
    // right, both within one step, turned the snake back onto itself.
    const sf::Vector2i heading = m_turns.empty() ? m_deltaPos : m_turns.back();
    if (turn != heading && turn != -heading && m_turns.size() < s_maxQueuedTurns)
    {
        m_turns.push_back(turn);
    }
}

void Game::Update(float dt)
{
    if (m_gameStart)
    {
        UpdateSnake(dt);
    }
}

void Game::Render(sf::RenderTarget& target)
{
    m_board.RenderBorder(target);

    if (m_gameStart)
    {
        m_snake.Render(target, m_board);
        m_goal.Render(target, m_board);
        target.draw(m_scoreText);
    }

    // Text goes on top, so the snake never covers it.
    if (!m_gameStart || m_gameOver)
    {
        target.draw(m_dimmer);
        target.draw(m_titleText);
        target.draw(m_lineText);
        target.draw(m_secondLineText);
    }
}

void Game::UpdateSnake(float dt)
{
    if (!m_gameOver)
    {
        // Manage discrete movement
        m_snakeMoveTimer += dt;
        if (m_snakeMoveTimer >= m_snakeMovePeriod)
        {
            m_snakeMoveTimer = 0.0f;

            if (!m_turns.empty())
            {
                m_deltaPos = m_turns.front();
                m_turns.pop_front();
            }

            const sf::Vector2i nextPos = m_snake.GetNextHeadPosition(m_deltaPos);
            if (!m_board.IsInsideBoard(nextPos) || m_snake.IsInTileExceptEnd(nextPos))
            {
                m_gameOver = true;
                ShowMessage("GAME OVER", "Score: " + std::to_string(m_score), "Press Enter to play again");
                m_deathSound.play();
            }
            else
            {
                const bool eating = nextPos == m_goal.GetPosition();

                if (eating)
                {
                    m_snake.Grow();
                    if (m_snakeMovePeriod >= 0.1f)
                    {
                        m_snakeMovePeriod -= 0.01f;
                    }
                    // (*)
                }

                m_snake.Move(m_deltaPos);

                // If we respawn inside de other of (*), is possible that goal
                // respawn left to snake and in that case goal won't be eaten!
                if (eating)
                {
                    m_goal.Respawn(m_random, m_board, m_snake);
                    AddScore();
                    m_growSound.play();
                }
            }
        }
    }
}

void Game::NewGame()
{
    m_snake = Snake({ 2, 2 });
    m_goal.Respawn(m_random, m_board, m_snake);
    m_deltaPos = { 1, 0 };
    m_turns.clear();
    m_snakeMovePeriod = s_startMovePeriod;
    m_snakeMoveTimer = 0.0f;
    m_score = 0;
    m_scoreText.setString("Score: " + std::to_string(m_score));
    m_gameOver = false;
    m_gameStart = true;
}

void Game::AddScore()
{
    m_score++;
    m_scoreText.setString("Score: " + std::to_string(m_score));
}

void Game::ShowMessage(const sf::String& title, const sf::String& line, const sf::String& secondLine)
{
    // Centre each line horizontally, on whole pixels so the font stays sharp.
    auto place = [](sf::Text& text, const sf::String& string, float y)
    {
        text.setString(string);
        text.setPosition({ std::round((s_screenWidth - text.getLocalBounds().size.x) / 2.0f), y });
    };

    place(m_titleText, title, 232.0f);
    place(m_lineText, line, 312.0f);
    place(m_secondLineText, secondLine, 344.0f);
}
