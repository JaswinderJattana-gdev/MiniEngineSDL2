#include "NavigationGrid2D.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <queue>
#include <cstddef>

namespace
{
    struct OpenNode
    {
        int index = -1;
        double fScore = 0.0;
    };

    struct OpenNodeGreater
    {
        bool operator()(const OpenNode& a, const OpenNode& b) const
        {
            return a.fScore > b.fScore;
        }
    };

    int DirectionSign(int value)
    {
        if (value > 0)
            return 1;

        if (value < 0)
            return -1;

        return 0;
    }

    double Heuristic(int ax, int ay, int bx, int by)
    {
        const int dx = std::abs(ax - bx);
        const int dy = std::abs(ay - by);

        constexpr double straightCost = 1.0;
        constexpr double diagonalCost = 1.41421356237;

        const int diagonalSteps = std::min(dx, dy);
        const int straightSteps = std::max(dx, dy) - diagonalSteps;

        return diagonalSteps * diagonalCost +
            straightSteps * straightCost;
    }
}

void NavigationGrid2D::Build(
    int worldW,
    int worldH,
    int cellSize,
    const std::vector<SDL_Rect>& obstacles,
    int agentClearance
)
{
    Clear();

    if (worldW <= 0 || worldH <= 0 || cellSize <= 0)
        return;

    worldW_ = worldW;
    worldH_ = worldH;
    cellSize_ = cellSize;
    agentClearance_ = std::max(0, agentClearance);

    columns_ = (worldW_ + cellSize_ - 1) / cellSize_;
    rows_ = (worldH_ + cellSize_ - 1) / cellSize_;

    walkable_.assign(
        static_cast<std::size_t>(columns_ * rows_),
        static_cast<unsigned char>(1)
    );

    occupied_.assign(walkable_.size(), 0);

    for (int y = 0; y < rows_; ++y)
    {
        for (int x = 0; x < columns_; ++x)
        {
            const SDL_Rect cell{x * cellSize_, y * cellSize_, cellSize_, cellSize_};
            for (const auto& obstacle : obstacles)
            {
                if (SDL_HasIntersection(&cell, &obstacle))
                {
                    occupied_[CellIndex(x, y)] = 1;
                    break;
                }
            }
            if (CellOverlapsObstacle(x, y, obstacles))
            {
                walkable_[CellIndex(x, y)] = 0;
            }
        }
    }
}

void NavigationGrid2D::Clear()
{
    worldW_ = 0;
    worldH_ = 0;
    cellSize_ = 0;
    columns_ = 0;
    rows_ = 0;
    walkable_.clear();
    occupied_.clear();
    agentClearance_ = 0;
}

bool NavigationGrid2D::IsBuilt() const
{
    return cellSize_ > 0 &&
        columns_ > 0 &&
        rows_ > 0 &&
        !walkable_.empty();
}

bool NavigationGrid2D::IsCellWalkable(int cellX, int cellY) const
{
    if (!IsCellInside(cellX, cellY))
        return false;

    return walkable_[CellIndex(cellX, cellY)] != 0;
}

void NavigationGrid2D::DebugRender(
    Renderer& renderer,
    const Camera2D& camera
) const
{
    if (!IsBuilt())
        return;

    SDL_Renderer* rawRenderer = renderer.Raw();

    // Save the renderer state so debug drawing cannot affect
    // enemies, targets, bullets, sprites, or the HUD.
    Uint8 oldR = 255;
    Uint8 oldG = 255;
    Uint8 oldB = 255;
    Uint8 oldA = 255;

    SDL_BlendMode oldBlendMode = SDL_BLENDMODE_NONE;

    SDL_GetRenderDrawColor(
        rawRenderer,
        &oldR,
        &oldG,
        &oldB,
        &oldA
    );

    SDL_GetRenderDrawBlendMode(
        rawRenderer,
        &oldBlendMode
    );

    SDL_SetRenderDrawBlendMode(
        rawRenderer,
        SDL_BLENDMODE_NONE
    );

    for (int y = 0; y < rows_; ++y)
    {
        for (int x = 0; x < columns_; ++x)
        {
            SDL_Rect worldRect{
                x * cellSize_,
                y * cellSize_,
                cellSize_,
                cellSize_
            };

            if (worldRect.x + worldRect.w > worldW_)
                worldRect.w = worldW_ - worldRect.x;

            if (worldRect.y + worldRect.h > worldH_)
                worldRect.h = worldH_ - worldRect.y;

            SDL_Rect screenRect =
                camera.WorldToScreenRect(worldRect);

            // Display physical occupancy, not agent clearance.
            if (!occupied_[CellIndex(x, y)])
            {
                SDL_SetRenderDrawColor(
                    rawRenderer,
                    0,
                    220,
                    0,
                    255
                );
            }
            else
            {
                SDL_SetRenderDrawColor(
                    rawRenderer,
                    255,
                    40,
                    40,
                    255
                );
            }

            SDL_RenderDrawRect(
                rawRenderer,
                &screenRect
            );
        }
    }

    // Restore the exact state that existed before debug drawing.
    SDL_SetRenderDrawColor(
        rawRenderer,
        oldR,
        oldG,
        oldB,
        oldA
    );

    SDL_SetRenderDrawBlendMode(
        rawRenderer,
        oldBlendMode
    );
}

SDL_Point NavigationGrid2D::WorldToCell(
    const Vec2& worldPosition
) const
{
    if (!IsBuilt())
        return SDL_Point{ -1, -1 };

    int cellX = static_cast<int>(
        std::floor(worldPosition.x / cellSize_)
        );

    int cellY = static_cast<int>(
        std::floor(worldPosition.y / cellSize_)
        );

    cellX = std::clamp(cellX, 0, columns_ - 1);
    cellY = std::clamp(cellY, 0, rows_ - 1);

    return SDL_Point{ cellX, cellY };
}

Vec2 NavigationGrid2D::CellToWorldCenter(
    int cellX,
    int cellY
) const
{
    if (!IsCellInside(cellX, cellY))
        return Vec2{};

    return Vec2{
        cellX * static_cast<double>(cellSize_) +
            cellSize_ * 0.5,

        cellY * static_cast<double>(cellSize_) +
            cellSize_ * 0.5
    };
}

std::vector<Vec2> NavigationGrid2D::FindPath(
    const Vec2& startWorld,
    const Vec2& goalWorld
) const
{
    std::vector<Vec2> result;

    if (!IsBuilt())
        return result;

    auto nearest = [&](SDL_Point p) {
        if(IsCellWalkable(p.x,p.y)) return p;
        for(int radius=1;radius<=6;++radius){
            SDL_Point best{-1,-1}; int bestDist=999999;
            for(int dy=-radius;dy<=radius;++dy) for(int dx=-radius;dx<=radius;++dx){
                if(IsCellWalkable(p.x+dx,p.y+dy)&&dx*dx+dy*dy<bestDist){best={p.x+dx,p.y+dy};bestDist=dx*dx+dy*dy;}
            }
            if(best.x>=0)return best;
        }
        return p;
    };
    const SDL_Point startCell = nearest(WorldToCell(startWorld));
    const SDL_Point goalCell = nearest(WorldToCell(goalWorld));

    if (!IsCellWalkable(startCell.x, startCell.y) ||
        !IsCellWalkable(goalCell.x, goalCell.y))
    {
        return result;
    }

    const int startIndex = CellIndex(startCell.x, startCell.y);
    const int goalIndex = CellIndex(goalCell.x, goalCell.y);

    if (startIndex == goalIndex)
    {
        result.push_back(
            CellToWorldCenter(startCell.x, startCell.y)
        );
        return result;
    }

    const int nodeCount = columns_ * rows_;
    const double infinity =
        std::numeric_limits<double>::infinity();

    std::vector<double> gScore(
        static_cast<std::size_t>(nodeCount),
        infinity
    );

    std::vector<int> parent(
        static_cast<std::size_t>(nodeCount),
        -1
    );

    std::vector<unsigned char> closed(
        static_cast<std::size_t>(nodeCount),
        static_cast<unsigned char>(0)
    );

    std::priority_queue<
        OpenNode,
        std::vector<OpenNode>,
        OpenNodeGreater
    > open;

    gScore[startIndex] = 0.0;

    open.push(OpenNode{
        startIndex,
        Heuristic(
            startCell.x,
            startCell.y,
            goalCell.x,
            goalCell.y
        )
        });

    constexpr int directions[8][2] =
    {
        { 1, 0 },
        { -1, 0 },
        { 0, 1 },
        { 0, -1 },

        { 1, 1 },
        { 1, -1 },
        { -1, 1 },
        { -1, -1 }
    };

    bool found = false;

    while (!open.empty())
    {
        const OpenNode currentNode = open.top();
        open.pop();

        const int currentIndex = currentNode.index;

        if (closed[currentIndex] != 0)
            continue;

        closed[currentIndex] = 1;

        if (currentIndex == goalIndex)
        {
            found = true;
            break;
        }

        const SDL_Point currentCell =
            CellFromIndex(currentIndex);

        for (const auto& direction : directions)
        {
            const int nextX =
                currentCell.x + direction[0];

            const int nextY =
                currentCell.y + direction[1];

            if (!IsCellWalkable(nextX, nextY))
                continue;

            const bool isDiagonal =
                direction[0] != 0 &&
                direction[1] != 0;

            if (isDiagonal)
            {
                const int sideCellX =
                    currentCell.x + direction[0];

                const int sideCellY =
                    currentCell.y;

                const int verticalCellX =
                    currentCell.x;

                const int verticalCellY =
                    currentCell.y + direction[1];

                // Both neighbouring side cells must be open.
                // This prevents paths from cutting through corners.
                if (!IsCellWalkable(sideCellX, sideCellY) ||
                    !IsCellWalkable(verticalCellX, verticalCellY))
                {
                    continue;
                }
            }

            const int nextIndex = CellIndex(nextX, nextY);

            if (closed[nextIndex] != 0)
                continue;

            const double movementCost =
                isDiagonal
                ? 1.41421356237
                : 1.0;

            const double tentativeG =
                gScore[currentIndex] + movementCost;

            if (tentativeG >= gScore[nextIndex])
                continue;

            parent[nextIndex] = currentIndex;
            gScore[nextIndex] = tentativeG;

            const double fScore =
                tentativeG +
                Heuristic(
                    nextX,
                    nextY,
                    goalCell.x,
                    goalCell.y
                );

            open.push(OpenNode{ nextIndex, fScore });
        }
    }

    if (!found)
        return result;

    std::vector<int> reversedIndices;

    int current = goalIndex;
    while (current != -1)
    {
        reversedIndices.push_back(current);

        if (current == startIndex)
            break;

        current = parent[current];
    }

    if (reversedIndices.empty() ||
        reversedIndices.back() != startIndex)
    {
        return {};
    }

    std::reverse(
        reversedIndices.begin(),
        reversedIndices.end()
    );

    if (reversedIndices.empty())
        return result;

    // Convert the reconstructed path to grid cells first.
    std::vector<SDL_Point> pathCells;
    pathCells.reserve(reversedIndices.size());

    for (const int index : reversedIndices)
    {
        pathCells.push_back(
            CellFromIndex(index)
        );
    }

    // A path with one or two cells cannot be simplified further.
    if (pathCells.size() <= 2)
    {
        result.reserve(pathCells.size());

        for (const SDL_Point& cell : pathCells)
        {
            result.push_back(
                CellToWorldCenter(cell.x, cell.y)
            );
        }

        return result;
    }

    // Keep the starting cell.
    std::vector<SDL_Point> simplifiedCells;
    simplifiedCells.reserve(pathCells.size());
    simplifiedCells.push_back(pathCells.front());

    // Track the direction of the first path segment.
    int previousDirX = DirectionSign(
        pathCells[1].x - pathCells[0].x
    );

    int previousDirY = DirectionSign(
        pathCells[1].y - pathCells[0].y
    );

    // Keep only cells where the path changes direction.
    for (std::size_t i = 2; i < pathCells.size(); ++i)
    {
        const int currentDirX = DirectionSign(
            pathCells[i].x - pathCells[i - 1].x
        );

        const int currentDirY = DirectionSign(
            pathCells[i].y - pathCells[i - 1].y
        );

        if (currentDirX != previousDirX ||
            currentDirY != previousDirY)
        {
            // The previous cell is the turning point.
            simplifiedCells.push_back(
                pathCells[i - 1]
            );

            previousDirX = currentDirX;
            previousDirY = currentDirY;
        }
    }

    // Always preserve the final goal cell.
    simplifiedCells.push_back(pathCells.back());

    // Convert simplified cells to world-space centres.
    result.reserve(simplifiedCells.size());

    for (const SDL_Point& cell : simplifiedCells)
    {
        result.push_back(
            CellToWorldCenter(cell.x, cell.y)
        );
    }

    return result;
}

bool NavigationGrid2D::HasLineOfSight(
    const Vec2& startWorld,
    const Vec2& endWorld
) const
{
    if (!IsBuilt())
        return false;

    const SDL_Point start =
        WorldToCell(startWorld);

    const SDL_Point end =
        WorldToCell(endWorld);

    if (!IsCellWalkable(start.x, start.y) ||
        !IsCellWalkable(end.x, end.y))
    {
        return false;
    }

    // Bresenham-style traversal through grid cells.
    int x = start.x;
    int y = start.y;

    const int dx = std::abs(end.x - start.x);
    const int dy = std::abs(end.y - start.y);

    const int stepX =
        (start.x < end.x) ? 1 : -1;

    const int stepY =
        (start.y < end.y) ? 1 : -1;

    int error = dx - dy;

    while (true)
    {
        if (!IsCellWalkable(x, y))
            return false;

        if (x == end.x && y == end.y)
            break;

        const int previousX = x;
        const int previousY = y;

        const int error2 = error * 2;

        if (error2 > -dy)
        {
            error -= dy;
            x += stepX;
        }

        if (error2 < dx)
        {
            error += dx;
            y += stepY;
        }

        // If we moved diagonally, make sure we are not
        // cutting between two blocked neighbouring cells.
        if (x != previousX && y != previousY)
        {
            if (!IsCellWalkable(x, previousY) ||
                !IsCellWalkable(previousX, y))
            {
                return false;
            }
        }
    }

    return true;
}

bool NavigationGrid2D::IsCellInside(
    int cellX,
    int cellY
) const
{
    return cellX >= 0 &&
        cellY >= 0 &&
        cellX < columns_ &&
        cellY < rows_;
}

int NavigationGrid2D::CellIndex(
    int cellX,
    int cellY
) const
{
    return cellY * columns_ + cellX;
}

SDL_Point NavigationGrid2D::CellFromIndex(
    int index
) const
{
    return SDL_Point{
        index % columns_,
        index / columns_
    };
}

bool NavigationGrid2D::CellOverlapsObstacle(
    int cellX,
    int cellY,
    const std::vector<SDL_Rect>& obstacles
) const
{
    // Test the actual agent footprint at the cell centre, not the entire cell plus padding.
    const int cx = cellX * cellSize_ + cellSize_ / 2;
    const int cy = cellY * cellSize_ + cellSize_ / 2;
    SDL_Rect footprint{cx-agentClearance_,cy-agentClearance_,std::max(1,2*agentClearance_),std::max(1,2*agentClearance_)};
    if(footprint.x<0 || footprint.y<0 || footprint.x+footprint.w>worldW_ || footprint.y+footprint.h>worldH_) return true;
    for(const auto& obstacle:obstacles) if(SDL_HasIntersection(&footprint,&obstacle)) return true;
    return false;
}
