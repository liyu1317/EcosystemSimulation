#include "Plant.h"

#include <iostream>

Plant::Plant(std::string g, int a, int h, int px, int py)
    : Animal(std::move(g), a, h, px, py)
{
}

void Plant::showInfo() const
{
    std::cout << "【草】状态:" << (alive ? "存活" : "枯萎")
              << " 位置(" << x << "," << y << ") age:" << age
              << " hp:" << hp << '\n';
}

void Plant::move()
{
    // 草不会移动
}

bool Plant::canBear() const
{
    return false;
}

void Plant::saveToFile(std::ofstream& out) const
{
    out << 3 << " ";
    Animal::saveToFile(out);
    out << '\n';
}
