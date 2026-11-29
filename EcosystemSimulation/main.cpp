#include <cstdlib>
#include <ctime>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

#include "GrassLand.h"

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    int wolfCount = 0;
    int sheepCount = 0;
    int plantCount = 0;

    std::cout << "输入狼的数量：";
    std::cin >> wolfCount;
    std::cout << "输入羊的数量：";
    std::cin >> sheepCount;
    std::cout << "输入草的数量：";
    std::cin >> plantCount;

    GrassLand grass(wolfCount, sheepCount, plantCount);
    grass.showAllInfo();
    grass.showStatistics();

    while (true)
    {
        std::cout << "\n========生态模拟主菜单========\n";
        std::cout << "1.运行指定回合模拟\n";
        std::cout << "2.输出所有生物信息\n";
        std::cout << "3.输出种群统计\n";
        std::cout << "4.保存生态数据到文件\n";
        std::cout << "5.从文件读取恢复生态\n";
        std::cout << "0.退出程序\n";
        std::cout << "请输入你的操作：";

        int operation = 0;
        std::cin >> operation;

        if (operation == 0)
        {
            break;
        }

        if (operation == 1)
        {
            int runTime = 0;
            std::cout << "\n请输入模拟运行回合数：";
            std::cin >> runTime;

            for (int t = 0; t < runTime; ++t)
            {
                grass.runOneTurn();
            }

            grass.showAllInfo();
            grass.showStatistics();
        }
        else if (operation == 2)
        {
            grass.showAllInfo();
        }
        else if (operation == 3)
        {
            grass.showStatistics();
        }
        else if (operation == 4)
        {
            grass.saveLandToFile("ecosystem.txt");
        }
        else if (operation == 5)
        {
            grass.loadLandFromFile("ecosystem.txt");
            grass.showAllInfo();
            grass.showStatistics();
        }
    }

    std::cout << "程序结束\n";
    return 0;
}
