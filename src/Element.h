#ifndef ELEMENT_H
#define ELEMENT_H

#include "ElementTypes.h"
#include "raylib.h"
#include <stdlib.h>

class Element;
using ElementPtr = Element *;
using ElementGrid = ElementPtr **;

class Element {
public:
    Element(int gridx, int gridy, ElementGrid grid);
    virtual ~Element() = default;

    void Update(Color *pixels);
    virtual void Step();

    bool stepped = false;

    ElementState getState() const
    {
        return properties.state;
    }
    ElementMovement getMovement() const
    {
        return properties.movement;
    }
    ElementType getType() const
    {
        return properties.type;
    }
    Color getColor() const
    {
        return properties.color;
    }
    float getWeight() const
    {
        return properties.weight;
    }

    int getGridX() const
    {
        return gridx;
    }
    int getGridY() const
    {
        return gridy;
    }
    void setGridPos(int x, int y)
    {
        gridx = x;
        gridy = y;
    }

protected:
    ElementGrid grid;
    int gridx, gridy;
    ElementProperties properties;
    Vector2 velocity = { 0, 0 };

    int getRandomValue(int min, int max) const;
    ElementPtr getElementAt(int x, int y) const;
    ElementPtr getToo(Direction direction) const;

    void swap(int x1, int y1, int x2, int y2);
    void swapWith(ElementPtr target);

    bool isValidPosition(int x, int y) const;
};

class Void : public Element {
public:
    Void(int gridx, int gridy, ElementGrid grid);
    void Step() override;
};

class Solid : public Element {
public:
    Solid(int gridx, int gridy, ElementGrid grid);
};

class MovableSolid : public Solid {
public:
    MovableSolid(int gridx, int gridy, ElementGrid grid);
    void Step() override;

protected:
    int searchDiagonally(int searchX, int searchY, int searchD, int *searchCount);
};

class Sand : public MovableSolid {
public:
    Sand(int gridx, int gridy, ElementGrid grid);
};

class ImovableSolid : public Solid {
public:
    ImovableSolid(int gridx, int gridy, ElementGrid grid);
    void Step() override;
};

class Stone : public ImovableSolid {
public:
    Stone(int gridx, int gridy, ElementGrid grid);
};

class Liquid : public Element {
public:
    Liquid(int gridx, int gridy, ElementGrid grid);
    void Step() override;

    void setVx(float val);
    void setColor(Color color);
    int getWhiteWater() const
    {
        return whiteWater;
    }

protected:
    int whiteWater = 0;
    void SearchLeftAndRight(int extra);
    Color getRandomBluishWhite(int shade) const;
};

class Water : public Liquid {
public:
    Water(int gridx, int gridy, ElementGrid grid);
};

class Gas : public Element {
public:
    Gas(int gridx, int gridy, ElementGrid grid);
    void Step() override;

protected:
    int spread;
    void SearchLeftAndRight();
    Color getRandomSmokeColor(float weight) const;
};

class Smoke : public Gas {
public:
    Smoke(int gridx, int gridy, ElementGrid grid);
};

#endif
