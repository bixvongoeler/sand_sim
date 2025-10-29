#include "Element.h"

Element::Element(int gridx, int gridy, ElementGrid grid)
{
    this->gridx = gridx;
    this->gridy = gridy;
    this->grid = grid;
}

// Returns False if Redraw Needed
void Element::Update(Color *pixels)
{
    // if (properties.type == VOID) {
    //     // printf("GridX: %d, GridY: %d, Index %d, Pixels Size: %d", gridx,
    //     gridy, gridy * SimConfig::GRID_HEIGHT + gridx, SimConfig::GRID_WIDTH *
    //     SimConfig::GRID_HEIGHT); pixels[gridy * SimConfig::GRID_WIDTH + gridx]
    //     = properties.color; return;
    // }
    // const int startX = gridx;
    // const int startY = gridy;
    // const Color startC = properties.color;
    this->Step();
    pixels[gridy * SimConfig::GRID_WIDTH + gridx] = properties.color;
    // if (startX != gridx || startY != gridy || !ColorIsEqual(startC,
    // properties.color)) {
    //     pixels[gridy * SimConfig::GRID_WIDTH + gridx] = properties.color;
    // }
}

void Element::Step()
{
    // Base implementation does nothing
}

int Element::getRandomValue(int min, int max) const
{
    return rand() % (max - min + 1) + min;
}

ElementPtr Element::getToo(Direction direction) const
{
    switch (direction) {
    case UP:
        return getElementAt(gridx, gridy - 1);
    case DOWN:
        return getElementAt(gridx, gridy + 1);
    case LEFT:
        return getElementAt(gridx - 1, gridy);
    case RIGHT:
        return getElementAt(gridx + 1, gridy);
    case UPLEFT:
        return getElementAt(gridx - 1, gridy - 1);
    case UPRIGHT:
        return getElementAt(gridx + 1, gridy - 1);
    case DOWNLEFT:
        return getElementAt(gridx - 1, gridy + 1);
    case DOWNRIGHT:
        return getElementAt(gridx + 1, gridy + 1);
    default:
        return nullptr;
    }
}

bool Element::isValidPosition(int x, int y) const
{
    return x >= 1 && x < SimConfig::GRID_WIDTH - 1 && y >= 1 &&
           y < SimConfig::GRID_HEIGHT - 1;
}

ElementPtr Element::getElementAt(int x, int y) const
{
    if (!isValidPosition(x, y)) {
        return nullptr;
    }

    if (grid[x][y] != nullptr) {
        return grid[x][y];
    }
    return nullptr;
}

void Element::swap(int x1, int y1, int x2, int y2)
{
    ElementPtr temp = grid[x1][y1];
    grid[x1][y1] = grid[x2][y2];
    grid[x2][y2] = temp;

    if (getElementAt(x1, y1)) {
        getElementAt(x1, y1)->setGridPos(x1, y1);
    }

    if (getElementAt(x2, y2)) {
        getElementAt(x2, y2)->setGridPos(x2, y2);
    }
}

void Element::swapWith(ElementPtr target)
{
    if (target == nullptr) {
        return;
    }
    swap(gridx, gridy, target->getGridX(), target->getGridY());
}
// Void implementation
Void::Void(int gridx, int gridy, ElementGrid grid)
    : Element(gridx, gridy, grid)
{
    properties.state = AIR;
    properties.movement = MOVEABLE;
    properties.type = VOID;
    properties.color = SimConfig::Colors::VOID_COLOR;
}

void Void::Step()
{
    // Do nothing
}

// Solid implementation
Solid::Solid(int gridx, int gridy, ElementGrid grid)
    : Element(gridx, gridy, grid)
{
    properties.state = SOLID;
}

// ImovableSolid implementation
ImovableSolid::ImovableSolid(int gridx, int gridy, ElementGrid grid)
    : Solid(gridx, gridy, grid)
{
    properties.movement = IMMOVABLE;
}

void ImovableSolid::Step()
{
    // Do nothing
}

int offset_val = 0;

// Stone implementation
Stone::Stone(int gridx, int gridy, ElementGrid grid)
    : ImovableSolid(gridx, gridy, grid)
{
    unsigned char r = getRandomValue(110, 150);

    offset_val += getRandomValue(-4, 4);
    if (abs(offset_val) > 50) {
        offset_val = getRandomValue(-25, 25);
    } else if (getRandomValue(0, 10) == 0) {
        offset_val += getRandomValue(-25, 25);
    }

    r += offset_val;

    // int dir = 1;
    // if (getRandomValue(0, 1) == 0) {
    //     dir = -1;
    // }

    // for (int i = 0; i <= 10; i += 2) {
    //     if (getRandomValue(0, i) == 0) {
    //         r += dir * getRandomValue(i, std::min(40, 4 + (i * 4)));
    //     }
    // }

    // unsigned char a = getRandomValue(100, 255);
    properties.color = CLITERAL(Color){ r, r, r, 255 };
    properties.type = STONE;
}

// MovableSolid implementation
MovableSolid::MovableSolid(int gridx, int gridy, ElementGrid grid)
    : Solid(gridx, gridy, grid)
{
    properties.movement = MOVEABLE;
}

void MovableSolid::Step()
{
    if (stepped) {
        return;
    }
    stepped = true;

    // Core simulation logic for movable solids
    int distance = 0;
    for (int i = 1; i <= velocity.y + 1; i++) {
        ElementPtr elemBelow = getElementAt(gridx, gridy + i);
        if (elemBelow == nullptr) {
            distance = -1;
            break;
        }
        ElementState state = elemBelow->getState();
        ElementMovement movement = elemBelow->getMovement();
        if (state == AIR || state == LIQUID || state == GAS) {
            distance = i;
        } else if (movement == IMMOVABLE) {
            distance = i - 1;
            break;
        }
    }

    ElementPtr elemBelow = getElementAt(gridx, gridy + distance);
    if (distance < 0) {
        grid[gridx][gridy] = new Void(gridx, gridy, grid);
        delete this;
        return;
    } else if (distance != 0) {
        if (elemBelow != nullptr) {
            swapWith(elemBelow);
            if ((elemBelow = getElementAt(gridx, gridy + distance)) != nullptr) {
                if (elemBelow->getState() == LIQUID) {
                    velocity.y /= 2;
                } else if (elemBelow->getState() == SOLID) {
                    int movx = velocity.y * properties.inertia;
                    int searchD = getRandomValue(0, 1);
                    if (searchD == 0) {
                        searchD = -1;
                    }
                    int hdistance = 0;
                    for (int i = 1; i <= movx; i++) {
                        ElementPtr elemHorizontal =
                            getElementAt(gridx + (i * searchD), gridy);

                        if (elemHorizontal == nullptr) {
                            hdistance = -1;
                            break;
                        } else if (elemHorizontal->getState() == AIR) {
                            hdistance = i;
                        } else if (elemHorizontal->getState() == LIQUID) {
                            hdistance = i - 1;
                        } else if (elemHorizontal->getState() == SOLID) {
                            hdistance = i - 1;
                            break;
                        }
                    }

                    if (hdistance == -1) {
                        grid[gridx][gridy] = new Void(gridx, gridy, grid);
                        delete this;
                        return;
                    } else if (hdistance != 0) {
                        swapWith(getElementAt(gridx + (searchD * hdistance), gridy));
                        velocity.y = 0;
                    }
                }
            }
            if (getRandomValue(0, 2) > 0) {
                velocity.y += 0.5;
            }
            if (elemBelow != nullptr && elemBelow->getState() == LIQUID) {
                velocity.y /= 2;
            }
            return;
        }
    } else {
        // Search diagonally down for a place to move
        int searchD = getRandomValue(0, 1);
        int searchCount = 0;
        int found = searchDiagonally(gridx, gridy, searchD, &searchCount);
        if (found == -1) {
            if (searchD == 0) {
                searchD = 1;
            } else {
                searchD = 0;
            }
            found = searchDiagonally(gridx, gridy, searchD, &searchCount);
        }
        velocity.y += 0.5;
        if (getElementAt(gridx, gridy + 1) != nullptr &&
            getElementAt(gridx, gridy + 1)->getState() == SOLID) {
            velocity.y = 0;
        }
    }
}

int MovableSolid::searchDiagonally(int searchX, int searchY, int searchD,
                                   int *searchCount)
{
    if (*searchCount > 10) {
        return -1;
    }
    if (searchD == 0) {
        searchX = searchX - 1;
    } else {
        searchX = searchX + 1;
    }
    searchY = searchY + 1;

    ElementPtr searchElem = getElementAt(searchX, searchY);
    if (searchElem == nullptr) {
        return -1;
    }
    ElementState state = searchElem->getState();
    if (state == AIR) {
        ElementPtr searchBelow = getElementAt(searchX, searchY + 1);
        if (searchBelow != nullptr && searchBelow->getState() == AIR) {
            swapWith(searchBelow);
            return 1;
        }
        swapWith(searchElem);
        return 1;
    } else if (state == SOLID && searchElem->getMovement() == IMMOVABLE) {
        return -1;
    } else if (state == SOLID && searchElem->getMovement() == MOVEABLE) {
        (*searchCount)++;
        return searchDiagonally(searchX, searchY, searchD, searchCount);
    } else if (state == LIQUID || state == GAS) {
        // Try to move the liquid out of the way
        ElementPtr searchAbove = getElementAt(searchX, searchY - 1);
        if (searchAbove != nullptr && searchAbove->getState() == AIR) {
            swap(searchX, searchY, searchX, searchY - 1);
            swap(gridx, gridy, searchX, searchY);
            return 1;
        } else {
            (*searchCount)++;
            return searchDiagonally(searchX, searchY, searchD, searchCount);
        }
    } else {
        return -2;
    }
}

// Sand implementation
Sand::Sand(int gridx, int gridy, ElementGrid grid)
    : MovableSolid(gridx, gridy, grid)
{
    float scale = getRandomValue(70, 100) / 100.0f;
    unsigned char r = getRandomValue(200, 220) * scale;
    unsigned char g = getRandomValue(165, 180) * scale;
    unsigned char b = getRandomValue(125, 145) * scale;
    properties.color = CLITERAL(Color){ r, g, b, 255 };
    properties.type = SAND;
    properties.inertia = SimConfig::Physics::SAND_INERTIA;
}

// Liquid implementation
Liquid::Liquid(int gridx, int gridy, ElementGrid grid)
    : Element(gridx, gridy, grid)
{
    properties.state = LIQUID;
    velocity.y = 0;
    whiteWater = 0;
}

void Liquid::setVx(float val)
{
    if ((val > 0 && velocity.x < 0) || (val < 0 && velocity.x > 0)) {
        velocity.x *= -1;
    }
}

void Liquid::setColor(Color color)
{
    properties.color = color;
}

void Liquid::Step()
{
    if (stepped) {
        return;
    }
    stepped = true;

    // Foam/whitewater visualization
    if (whiteWater > 6) {
        if (whiteWater > 18) {
            whiteWater = 18;
        }
        whiteWater -= getRandomValue(1, 3);
        if (whiteWater < 0) {
            whiteWater = 0;
        }
        properties.color = getRandomBluishWhite(whiteWater);
    } else if (whiteWater <= 4) {
        int val = getRandomValue(0, 150);
        if (val > 149) {
            properties.color = getRandomBluishWhite(whiteWater + getRandomValue(0, 3));
        } else if (val < 4) {
            ElementPtr elem;
            for (int xdir = -4; xdir <= 4; xdir++) {
                for (int ydir = -4; ydir <= 4; ydir++) {
                    elem = getElementAt(gridx + xdir, gridy + ydir);
                    if (elem == nullptr) {
                        continue;
                    }
                    if (elem->getType() == WATER) {
                        Liquid *liquid = static_cast<Liquid *>(elem);
                        if (liquid->getWhiteWater() < 7) {
                            if (getRandomValue(0, 3) > 0) {
                                liquid->setColor(properties.color);
                            } else {
                                properties.color = liquid->getColor();
                            }
                        }
                    }
                }
            }
        }
    }

    // Main movement logic
    int distance = 0;
    for (int i = 1; i <= (velocity.y + 1); i++) {
        ElementPtr elemBelow = getElementAt(gridx, gridy + i);
        if (elemBelow == nullptr) {
            distance = -1;
            break;
        }
        ElementState state = elemBelow->getState();
        if (state == AIR || state == GAS) {
            distance = i;
        } else if (state == SOLID || state == LIQUID) {
            distance = i - 1;
            break;
        }
    }

    ElementPtr elemBelow = getElementAt(gridx, gridy + distance);
    if (distance < 0) {
        grid[gridx][gridy] = new Void(gridx, gridy, grid);
        delete this;
        return;
    }

    if (distance != 0) {
        swapWith(elemBelow);
        whiteWater += distance;
        properties.color = getRandomBluishWhite(whiteWater);
        int extra = velocity.y - distance;
        if (extra < 0) {
            extra = 0;
        }
        if (getElementAt(gridx, gridy + 1) != nullptr) {
            if (getElementAt(gridx, gridy + 1)->getState() != SOLID) {
                if (getRandomValue(0, 2) > 0) {
                    velocity.y++;
                }
            } else {
                SearchLeftAndRight(extra);
            }
        } else {
            SearchLeftAndRight(extra);
        }
    } else if (distance == 0) {
        whiteWater--;
        if (whiteWater < 0) {
            whiteWater = 0;
        }
        velocity.y = 0;
        if (velocity.x == 0) {
            int searchD = getRandomValue(0, 1);
            if (searchD == 0) {
                searchD = -1;
            }
            velocity.x = getRandomValue(0, properties.dispersionRate) * searchD;
        } else if (velocity.x > properties.dispersionRate * 4) {
            velocity.x *= 0.9;
        } else {
            velocity.x *= 1.05;
        }
        SearchLeftAndRight(0);
    }
}

void Liquid::SearchLeftAndRight(int extra)
{
    // Search left/right for a place to move
    if (velocity.x == 0) {
        int searchD = getRandomValue(0, 1);
        if (searchD == 0) {
            searchD = -1;
        }
        velocity.x =
            searchD * getRandomValue(1 + extra, properties.dispersionRate + extra);
    }

    int hdistance = 0;
    int vdistance = 0;

    int searchD, searchDy = 0;
    if (GetRandomValue(0, 3) == 0) {
        searchDy = 1;
    }
    if (velocity.x > 0) {
        searchD = 1;
    } else if (velocity.x < 0) {
        searchD = -1;
    } else {
        return;
    }

    int vx_mag = abs(velocity.x);
    for (int i = 1; i <= vx_mag; i++) {
        ElementPtr elemHorizontal = getElementAt(gridx + (i * searchD), gridy + searchDy);

        if (elemHorizontal == nullptr) {
            hdistance = -1;
            break;
        }

        ElementState state = elemHorizontal->getState();
        if (state == AIR) {
            hdistance = i;
            vdistance = 0;
        } else if (state == LIQUID) {
            int jump = getRandomValue(1, 3);
            for (int j = 1; j <= jump; j++) {
                ElementPtr elemAbove = getElementAt(gridx + (i * searchD), gridy - j);
                if (elemAbove != nullptr && elemAbove->getState() == AIR) {
                    hdistance = i;
                    vdistance = j;
                    break;
                }
            }
        } else if (state == SOLID) {
            break;
        }
    }

    if (hdistance == -1) {
        grid[gridx][gridy] = new Void(gridx, gridy, grid);
        delete this;
        return;
    } else if (hdistance != 0) {
        whiteWater += hdistance * 0.6;
        properties.color = getRandomBluishWhite(whiteWater);
        swapWith(getElementAt(gridx + (searchD * hdistance), gridy + searchDy));
        velocity.x *= 0.97;
    } else {
        // Search other direction
        whiteWater = 0;
        velocity.x *= -1;
    }
}

Color Liquid::getRandomBluishWhite(int shade) const
{
    // Ensure shade is within 0-8 range
    shade = (shade < 1) ? 1 : (shade > 7) ? 7 : shade;

    // Calculate base values for smooth gradient
    unsigned char rBase = 50 + (shade * 20); // 50->210
    unsigned char gBase = 195 + (shade * 6); // 195->243
    unsigned char bBase = 220 + (shade * 3); // 220->244

    // Add small random variation
    unsigned char r = getRandomValue(rBase - 4, rBase + 4);
    unsigned char g = getRandomValue(gBase - 2, gBase + 2);
    unsigned char b = getRandomValue(bBase - 2, bBase + 2);

    return CLITERAL(Color){ r, g, b, (unsigned char)getRandomValue(110, 140) };
}

// Water implementation
Water::Water(int gridx, int gridy, ElementGrid grid)
    : Liquid(gridx, gridy, grid)
{
    properties.color = getRandomBluishWhite(getRandomValue(0, 2));
    properties.type = WATER;
    properties.dispersionRate = SimConfig::Physics::WATER_DISPERSION_RATE;
}

// Gas implementation
Gas::Gas(int gridx, int gridy, ElementGrid grid)
    : Element(gridx, gridy, grid)
{
    properties.state = GAS;
    properties.movement = MOVEABLE;
}

void Gas::Step()
{
    if (stepped) {
        return;
    }
    stepped = true;

    // Random color variations
    int val = getRandomValue(0, 80);
    if (val > 78) {
        properties.color = getRandomSmokeColor(properties.weight);
    }

    // Main rising movement logic
    int distance = 0;
    int swapDistance = 0;
    for (int i = 1; i <= (velocity.y + 1); i++) {
        ElementPtr elemAbove = getElementAt(gridx, gridy - i);
        if (elemAbove == nullptr) {
            distance = -1;
            break;
        }
        ElementState state = elemAbove->getState();
        if (state == AIR) {
            distance = i;
        } else if (state == GAS) {
            if (static_cast<Gas *>(elemAbove)->getWeight() < properties.weight) {
                swapDistance = i;
            }
        } else if (state == SOLID || state == LIQUID) {
            break;
        }
    }

    ElementPtr elemAbove = getElementAt(gridx, gridy - distance);
    if (distance == -1) {
        grid[gridx][gridy] = new Void(gridx, gridy, grid);
        delete this;
        return;
    } else if (distance != 0) {
        if (swapDistance != 0) {
            for (int i = 0; i < swapDistance; i++) {
                swapWith(getElementAt(gridx, gridy - 1));
            }
        } else {
            swapWith(elemAbove);
        }

        int extra = velocity.y - distance;
        if (extra > 0) {
            if (velocity.x > 0) {
                velocity.x += extra;
            } else if (velocity.x < 0) {
                velocity.x -= extra;
            } else {
                velocity.x = getRandomValue(-1 * extra, extra);
            }
            SearchLeftAndRight();
        }
        velocity.y++;
    } else if (distance == 0 && swapDistance > 0) {
        for (int i = 0; i < swapDistance; i++) {
            swapWith(getElementAt(gridx, gridy - 1));
        }
    } else if (distance == 0) {
        if (velocity.y == 0) {
            velocity.y++;
        } else {
            velocity.y = 0;
            if (velocity.x == 0) {
                velocity.x = getRandomValue(-1 * spread, spread);
            }
            SearchLeftAndRight();
        }
    }
}

void Gas::SearchLeftAndRight()
{
    if (velocity.x == 0) {
        int searchD = getRandomValue(0, 1);
        if (searchD == 0) {
            searchD = -1;
        }
        velocity.x = spread * searchD;
    }

    int hdistance = 0;
    int swapDistance = 0;

    int searchD;
    if (velocity.x > 0) {
        searchD = 1;
    } else if (velocity.x < 0) {
        searchD = -1;
    } else {
        return;
    }

    int vx_mag = abs(velocity.x);
    for (int i = 1; i <= vx_mag; i++) {
        ElementPtr elemHorizontal = getElementAt(gridx + (i * searchD), gridy);

        if (elemHorizontal == nullptr) {
            hdistance = -1;
            break;
        }

        ElementState state = elemHorizontal->getState();
        if (state == AIR) {
            hdistance = i;
        } else if (state == GAS) {
            if (static_cast<Gas *>(elemHorizontal)->getWeight() < properties.weight) {
                swapDistance = i;
            }
        } else if (state == SOLID || state == LIQUID) {
            break;
        }
    }

    if (hdistance == -1) {
        grid[gridx][gridy] = new Void(gridx, gridy, grid);
        delete this;
        return;
    } else if (hdistance != 0) {
        if (swapDistance != 0) {
            for (int i = 0; i < swapDistance; i++) {
                swapWith(getElementAt(gridx + searchD, gridy));
            }
        } else {
            swapWith(getElementAt(gridx + (searchD * hdistance), gridy));
        }
        velocity.x--;
    } else if (hdistance == 0 && swapDistance > 0) {
        for (int i = 0; i < swapDistance; i++) {
            swapWith(getElementAt(gridx + searchD, gridy));
        }
    } else {
        // Search other direction
        velocity.x *= -1;
    }
}

Color Gas::getRandomSmokeColor(float weight) const
{
    // Ensure weight is in 0.0 to 1.0 range
    weight = (weight < 0.0f) ? 0.0f : (weight > 1.0f) ? 1.0f : weight;

    // Calculate base range for this weight level
    // Creates 5 distinct ranges: 255-240, 225-210, 195-180, 165-150, 135-120
    unsigned char baseMax = 255 - (unsigned char)(weight * 200);
    unsigned char baseMin = baseMax - 15;
    unsigned char baseValue = getRandomValue(baseMin, baseMax);

    // Small variation within weight class to maintain distinct layers
    int variation = getRandomValue(-8, 8);

    // More dramatic opacity progression
    unsigned char alphaBase = 130 + (unsigned char)(weight * 100);

    // Calculate final color values
    unsigned char r = baseValue + variation;
    unsigned char g = baseValue + variation;
    unsigned char b = baseValue + variation - 15; // Darker blue for better depth
    unsigned char a = getRandomValue(alphaBase - 15, alphaBase + 15);

    return CLITERAL(Color){ r, g, b, a };
}

// Smoke implementation
Smoke::Smoke(int gridx, int gridy, ElementGrid grid)
    : Gas(gridx, gridy, grid)
{
    properties.weight = getRandomValue(1, 100) / 100.0f;
    properties.color = getRandomSmokeColor(properties.weight);
    properties.type = SMOKE;
    spread = SimConfig::Physics::SMOKE_SPREAD_FACTOR - (properties.weight * 5);
    velocity.y = 0;
    velocity.x = getRandomValue(-spread, spread);
}
