#include "Game.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({ Game::s_screenWidth, Game::s_screenHeight }), "Snake",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    Game game;
    sf::Clock clock;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Escape)
                {
                    window.close();
                }
                else
                {
                    game.HandleKey(key->code);
                }
            }
        }

        if (!window.isOpen())
        {
            break;
        }

        // Pause while the window is in the background, so switching to
        // another application doesn't leave the snake to crash.
        const float dt = clock.restart().asSeconds();
        if (window.hasFocus())
        {
            game.Update(dt);
        }

        window.clear();
        game.Render(window);
        window.display();
    }

    return 0;
}
