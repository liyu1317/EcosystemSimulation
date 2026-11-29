#pragma once

#include "Animal.h"

// 羊类：公有继承 Animal
class Sheep : public Animal
{
public:
    Sheep(std::string g, int a, int h, int px, int py);

    void escape();
    void showInfo() const override;
    bool canBear() const override;
    void saveToFile(std::ofstream& out) const override;
};
