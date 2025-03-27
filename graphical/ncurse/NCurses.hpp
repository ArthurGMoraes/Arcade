/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** ncurses
*/

#pragma once
#include "../../core/IGraphic.hpp"

class NCurses : public IGraphic {
public:
    void init() override;
    void close() override;
    bool pollEvent(InputEvent &event) override;
    void draw(int x, int y, char c) override;
    void clear() override;
};