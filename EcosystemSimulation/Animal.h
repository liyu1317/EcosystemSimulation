#pragma once

#include <fstream>
#include <string>
#include <utility>

// 动物抽象基类【类与对象；继承；抽象类纯虚函数】
class Animal
{
public:
    std::string gender; // 性别
    int age;            // 年龄
    int hp;             // 血量
    int x;              // 横坐标
    int y;              // 纵坐标
    bool alive;         // 是否存活

    Animal(std::string g, int a, int h, int px, int py);
    virtual ~Animal();

    bool isAlive() const;
    void setHp(int h);
    void addAge();
    int getX() const;
    int getY() const;
    void setPos(int nx, int ny);

    // 纯虚函数：由派生类实现，用于多态显示
    virtual void showInfo() const = 0;

    // 不同生物的移动、繁殖、文件读写规则
    virtual void move();
    virtual bool canBear() const = 0;
    virtual void saveToFile(std::ofstream& out) const;
    virtual void loadFromFile(std::ifstream& in);
};

