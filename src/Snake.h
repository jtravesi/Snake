#pragma once

#include "Board.h"
#include <vector>

class Snake
{
private:
    class Segment
    {
    public:
        // Constructor
        Segment(const sf::Vector2i& cellPos, const sf::Color& color);

        // Functions
        void Follow(const Segment& nextSegment);
        void Move(const sf::Vector2i& deltaPos);

        // Render
        void Render(sf::RenderTarget& target, Board& board);

        // Getters
        const sf::Vector2i& GetPosition() const { return m_position; }

    private:
        sf::Vector2i m_position;
        sf::Color m_color;
    };

public:
    // Constructor
    Snake(const sf::Vector2i& position);

    // Functions
    void Move(const sf::Vector2i& deltaPos);
    void Grow();
    // Whether any segment but the tail, which moves away on the next step,
    // is on the tile
    bool IsInTileExceptEnd(const sf::Vector2i& tilePos) const;
    bool IsInTile(const sf::Vector2i& tilePos) const;
    sf::Vector2i GetNextHeadPosition(const sf::Vector2i& deltaPos) const;

    // Render
    void Render(sf::RenderTarget& target, Board& board);

private:
    std::vector<Segment> m_segments;
    // Yellow head, body striped in green and purple
    static inline const sf::Color s_headColor{ sf::Color::Yellow };
    static inline const sf::Color s_bodyColor1{ sf::Color::Green };
    static inline const sf::Color s_bodyColor2{ 163, 73, 164 };
};
