#include "Sheep.h"

#include <algorithm>
#include <cstdlib>
#include <iostream>

Sheep::Sheep(std::string g, int a, int h, int px, int py)
    : Animal(std::move(g), a, h, px, py)
{
}

void Sheep::escape()
{
    if (!alive)
    {
        return;
    }

    x = std::clamp(x + std::rand() % 3 - 1, 0, 9);
    y = std::clamp(y + std::rand() % 3 - 1, 0, 9);
    std::cout << "  >> 小羊逃跑，更换位置！\n";
}

void Sheep::showInfo() const
{
    std::cout << "【羊】性别:" << gender << " 年龄:" << age
              << " 血量:" << hp << " 位置(" << x << "," << y << ") "
              << (alive ? "存活" : "死亡") << '\n';
}

bool Sheep::canBear() const
{
    return alive && age >= 1 && age <= 4;
}

void Sheep::saveToFile(std::ofstream& out) const
{
    out << 2 << " ";
    Animal::saveToFile(out);
    out << '\n';
}
