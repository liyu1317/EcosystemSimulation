#pragma once

#include "Animal.h"

// 草类：公有继承 Animal，作为羊的食物
class Plant : public Animal
{
public:
    Plant(std::string g, int a, int h, int px, int py);

    void showInfo() const override;
    void move() override;
    bool canBear() const override;
    void saveToFile(std::ofstream& out) const override;
};
