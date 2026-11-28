#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

class Board
{
public:
    // Constructor
    Board(
        const sf::Vector2f& position,
        const sf::Color& borderColor, float borderSize, float padding = 2.0f
    );

    // Render
    void RenderCell(sf::RenderTarget& target, const sf::Vector2i& cellPos, sf::Color color);
    void RenderBorder(sf::RenderTarget& target);

    // Functions
    bool IsInsideBoard(const sf::Vector2i& cellPos) const;

    // Getters
    int GetWidth() const { return s_width; }
    int GetHeight() const { return s_height; }

private:
    // Size, in cells and pixels
    static constexpr int s_width = 35;
    static constexpr int s_height = 25;
    static constexpr int s_cellSize = 20;

    // Cells
    std::vector<sf::RectangleShape> m_cells;

    // Border
    sf::RectangleShape m_border;
};
