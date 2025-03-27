/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** snake
*/

#pragma once

#include "../core/IGame.hpp"

class Snake : public IGame {
private:
    int _score;
    // ... (autres membres)
public:
    Snake();
    void init() override;
    void update() override;
    void handleInput(int key) override;
    int getScore() const override;
    bool isOver() const override;
    const std::string& getName() const override;
};