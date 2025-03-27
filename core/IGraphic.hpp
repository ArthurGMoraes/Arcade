/*
** EPITECH PROJECT, 2025
** graphic interface
** File description:
** graphic interface
*/

#pragma once

struct InputEvent {
    int key;
    bool pressed;
};

class IGraphic {
public:
    virtual ~IGraphic() = default;
    virtual void init() = 0;
    virtual void close() = 0;
    virtual bool pollEvent(InputEvent &event) = 0;
    virtual void draw(int x, int y, char c) = 0;  // Dessin ASCII (ex: '#')
    virtual void clear() = 0;
};