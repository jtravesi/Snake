#include "Snake.h"

Snake::Segment::Segment(const sf::Vector2i& cellPos, const sf::Color& color)
    :
    m_position{ cellPos },
    m_color{ color }
{
}

void Snake::Segment::Follow(const Segment& nextSegment)
{
    m_position = nextSegment.m_position;
}

void Snake::Segment::Move(const sf::Vector2i& deltaPos)
{
    m_position += deltaPos;
}

void Snake::Segment::Render(sf::RenderTarget& target, Board& board)
{
    board.RenderCell(target, m_position, m_color);
}

Snake::Snake(const sf::Vector2i& position)
{
    m_segments.emplace_back(position, s_headColor);
}

void Snake::Move(const sf::Vector2i& deltaPos)
{
    for (std::size_t i = m_segments.size() - 1; i > 0; --i)
    {
        m_segments[i].Follow(m_segments[i - 1]);
    }

    m_segments.front().Move(deltaPos);
}

void Snake::Grow()
{
    // The new segment starts on the tail and follows it from the next step.
    const sf::Color& color = m_segments.size() % 2 == 0 ? s_bodyColor1 : s_bodyColor2;
    m_segments.emplace_back(m_segments.back().GetPosition(), color);
}

bool Snake::IsInTileExceptEnd(const sf::Vector2i& tilePos) const
{
    for (std::size_t i = 0; i + 1 < m_segments.size(); ++i)
    {
        if (m_segments[i].GetPosition() == tilePos)
        {
            return true;
        }
    }
    return false;
}

bool Snake::IsInTile(const sf::Vector2i& tilePos) const
{
    for (const auto& segment : m_segments)
    {
        if (segment.GetPosition() == tilePos)
        {
            return true;
        }
    }
    return false;
}

sf::Vector2i Snake::GetNextHeadPosition(const sf::Vector2i& deltaPos) const
{
    return m_segments.front().GetPosition() + deltaPos;
}

void Snake::Render(sf::RenderTarget& target, Board& board)
{
    for (Segment& segment : m_segments)
    {
        segment.Render(target, board);
    }
}
