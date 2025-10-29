#ifndef ELEMENT_TYPES_H
#define ELEMENT_TYPES_H

#include "Config.h"

enum ElementState { AIR, SOLID, LIQUID, GAS };

enum ElementMovement { MOVEABLE, IMMOVABLE };

enum ElementType { SAND, VOID, STONE, WATER, SMOKE };

enum Direction { UP, DOWN, LEFT, RIGHT, UPLEFT, UPRIGHT, DOWNLEFT, DOWNRIGHT };

struct ElementProperties {
    ElementState state;
    ElementMovement movement;
    ElementType type;
    Color color;
    float weight;
    int dispersionRate;
    float inertia;

    ElementProperties()
        : state(AIR)
        , movement(MOVEABLE)
        , type(VOID)
        , color(SimConfig::Colors::VOID_COLOR)
        , weight(0.0f)
        , dispersionRate(0)
        , inertia(0.0f)
    {
    }
};

#endif
