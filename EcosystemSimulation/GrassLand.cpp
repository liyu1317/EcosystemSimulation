#include "GrassLand.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

#include "Plant.h"
#include "Sheep.h"
#include "Wolf.h"

GrassLand::GrassLand(int wolfCount, int sheepCount, int plantCount)
{
    for (int i = 0; i < wolfCount; ++i)
    {
        const std::string gender = (std::rand() % 2 == 0) ? "雄性" : "雌性";
        const int age = std::rand() % 6 + 1;
        const int hp = std::rand() % 40 + 40;
        const int x = std::rand() % 10;
        const int y = std::rand() % 10;
        addAnimal(new Wolf(gender, age, hp, x, y));
    }

    for (int i = 0; i < sheepCount; ++i)
    {
        const std::string gender = (std::rand() % 2 == 0) ? "雄性" : "雌性";
        const int age = std::rand() % 4 + 1;
        const int hp = std::rand() % 30 + 30;
        const int x = std::rand() % 10;
        const int y = std::rand() % 10;
        addAnimal(new Sheep(gender, age, hp, x, y));
    }

    for (int i = 0; i < plantCount; ++i)
    {
        const int age = std::rand() % 3 + 1;
        const int hp = std::rand() % 20 + 10;
        const int x = std::rand() % 10;
        const int y = std::rand() % 10;
        addAnimal(new Plant("无", age, hp, x, y));
    }

    std::cout << "已生成狼、羊、草，存入vector容器！\n";
}

GrassLand::~GrassLand()
{
    for (Animal* animal : animalVec)
    {
        delete animal;
    }
    animalVec.clear();
    std::cout << "\nvector已清空，资源全部释放完毕\n";
}

void GrassLand::addAnimal(Animal* animal)
{
    animalVec.push_back(animal);
}

void GrassLand::delAnimal(Animal* animal)
{
    auto it = std::find(animalVec.begin(), animalVec.end(), animal);
    if (it != animalVec.end())
    {
        delete *it;
        animalVec.erase(it);
    }
}

void GrassLand::animalReproduce()
{
    std::vector<Animal*> newBorn;

    for (Animal* current : animalVec)
    {
        if (!current->canBear() || std::rand() % 2 != 0)
        {
            continue;
        }

        if (dynamic_cast<Wolf*>(current) != nullptr)
        {
            const std::string gender = std::rand() % 2 ? "雄性" : "雌性";
            newBorn.push_back(new Wolf(gender, 1, 30, current->getX(), current->getY()));
            std::cout << ">> 狼繁殖，诞生幼狼！\n";
        }
        else if (dynamic_cast<Sheep*>(current) != nullptr)
        {
            const std::string gender = std::rand() % 2 ? "雄性" : "雌性";
            newBorn.push_back(new Sheep(gender, 1, 20, current->getX(), current->getY()));
            std::cout << ">> 羊繁殖，诞生小羊！\n";
        }
    }

    for (Animal* baby : newBorn)
    {
        addAnimal(baby);
    }
}

void GrassLand::sheepEatGrass()
{
    for (Animal* animal : animalVec)
    {
        Sheep* sheep = dynamic_cast<Sheep*>(animal);
        if (sheep == nullptr || !sheep->isAlive())
        {
            continue;
        }

        for (Animal* item : animalVec)
        {
            Plant* plant = dynamic_cast<Plant*>(item);
            if (plant == nullptr || !plant->isAlive())
            {
                continue;
            }

            const int dx = std::abs(sheep->getX() - plant->getX());
            const int dy = std::abs(sheep->getY() - plant->getY());
            if (dx <= 1 && dy <= 1)
            {
                plant->setHp(0);
                sheep->hp += 15;
                std::cout << ">>羊吃到草，草枯萎，羊血量+15\n";
                break;
            }
        }
    }
}

void GrassLand::allAnimalMove()
{
    for (Animal* animal : animalVec)
    {
        if (animal->isAlive())
        {
            animal->move();
        }
    }
}

void GrassLand::hpDecay()
{
    for (Animal* animal : animalVec)
    {
        if (!animal->isAlive())
        {
            continue;
        }

        if (dynamic_cast<Wolf*>(animal) != nullptr)
        {
            animal->setHp(animal->hp - 8);
        }
        else if (dynamic_cast<Sheep*>(animal) != nullptr)
        {
            animal->setHp(animal->hp - 4);
        }
    }
}

void GrassLand::clearDeadAnimal()
{
    for (auto it = animalVec.begin(); it != animalVec.end();)
    {
        Animal* animal = *it;
        if (!animal->isAlive())
        {
            delete animal;
            it = animalVec.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void GrassLand::runOneTurn()
{
    std::cout << "\n=====新一轮模拟=====\n";

    allAnimalMove();

    for (Animal* animal : animalVec)
    {
        Wolf* wolf = dynamic_cast<Wolf*>(animal);
        if (wolf == nullptr || !wolf->isAlive())
        {
            continue;
        }

        for (Animal* target : animalVec)
        {
            Sheep* sheep = dynamic_cast<Sheep*>(target);
            if (sheep != nullptr && sheep->isAlive())
            {
                wolf->hunt(*sheep);
                break;
            }
        }
    }

    sheepEatGrass();
    hpDecay();
    animalReproduce();

    for (Animal* animal : animalVec)
    {
        if (!animal->isAlive())
        {
            continue;
        }

        animal->addAge();

        if (dynamic_cast<Wolf*>(animal) != nullptr && animal->age > 8)
        {
            animal->setHp(0);
            std::cout << "狼衰老死亡\n";
        }
        else if (dynamic_cast<Sheep*>(animal) != nullptr && animal->age > 5)
        {
            animal->setHp(0);
            std::cout << "羊衰老死亡\n";
        }
        else if (dynamic_cast<Plant*>(animal) != nullptr && animal->age > 4)
        {
            animal->setHp(0);
            std::cout << "草生命周期结束枯萎\n";
        }
    }

    clearDeadAnimal();
}

void GrassLand::showAllInfo() const
{
    std::cout << "\n----------生态当前状态----------\n";
    for (Animal* animal : animalVec)
    {
        animal->showInfo();
    }
}

void GrassLand::saveLandToFile(const std::string& filename) const
{
    std::ofstream out(filename);
    if (!out.is_open())
    {
        std::cout << "打开保存文件失败！\n";
        return;
    }

    out << animalVec.size() << '\n';
    for (Animal* animal : animalVec)
    {
        animal->saveToFile(out);
    }

    std::cout << "【实验六 文件流】生态数据已经保存到 " << filename << '\n';
}

void GrassLand::loadLandFromFile(const std::string& filename)
{
    for (Animal* animal : animalVec)
    {
        delete animal;
    }
    animalVec.clear();

    std::ifstream in(filename);
    if (!in.is_open())
    {
        std::cout << "读取文件失败，文件不存在\n";
        return;
    }

    int total = 0;
    if (!(in >> total))
    {
        std::cout << "读取文件内容失败\n";
        return;
    }

    for (int i = 0; i < total; ++i)
    {
        int type = 0;
        if (!(in >> type))
        {
            break;
        }

        Animal* animal = nullptr;
        if (type == 1)
        {
            animal = new Wolf("", 0, 0, 0, 0);
        }
        else if (type == 2)
        {
            animal = new Sheep("", 0, 0, 0, 0);
        }
        else if (type == 3)
        {
            animal = new Plant("", 0, 0, 0, 0);
        }

        if (animal != nullptr)
        {
            animal->loadFromFile(in);
            addAnimal(animal);
        }
    }

    std::cout << "【实验六 文件流】成功读取文件，恢复生态模拟！\n";
}

void GrassLand::showStatistics() const
{
    int wolfCount = 0;
    int sheepCount = 0;
    int plantCount = 0;

    for (Animal* animal : animalVec)
    {
        if (dynamic_cast<Wolf*>(animal) != nullptr)
        {
            ++wolfCount;
        }
        else if (dynamic_cast<Sheep*>(animal) != nullptr)
        {
            ++sheepCount;
        }
        else if (dynamic_cast<Plant*>(animal) != nullptr)
        {
            ++plantCount;
        }
    }

    std::cout << "\n====种群统计====\n";
    std::cout << "存活狼：" << wolfCount << "只 | 存活羊：" << sheepCount
              << "只 | 存活草：" << plantCount << "株\n";
}
