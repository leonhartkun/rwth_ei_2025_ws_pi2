//============================================================================
// Name        : Aufgabenblock.cpp
// Author      : Jiakun Yu
// Version     :
// Copyright   : RWTH IP2
// Description : Hello World in C++, Ansi-style
//============================================================================

#include "Weg.h"
#include "PKW.h"
#include "Fahrrad.h"
#include "Fahrausnahme.h"
#include "Fahrzeug.h"
#include "Global.h"
#include "SimuClient.h"
#include <memory>
#include <iostream>
#include <iomanip>
#include <random>

using namespace std;
void v_print_vliste(const vertagt::VListe<int>& r_liste)
{
    for (int wert : r_liste)
    {
        std::cout << wert << " ";
    }
    std::cout << std::endl;
}
void vAufgabe4()
{
    Weg weg1("A4", 120.5);

    // 添加车辆（使用 unique_ptr）
    weg1.vAnnahme(std::make_unique<Fahrzeug>("Audi"));
    weg1.vAnnahme(std::make_unique<Fahrzeug>("BMW"));
    weg1.vAnnahme(std::make_unique<Fahrzeug>("Tesla"));

    // 输出结果
    Weg::vKopf();
    std::cout << weg1 << std::endl;
}
void vAufgabe5()
{
    // 1. 建一条路
    Weg weg_auto("A4", 100.0, Tempolimit::Autobahn);

    // 2. 建三辆车：两辆 PKW，一辆 Fahrrad
    auto p_bmw  = std::make_unique<PKW>("BMW",   120.0, 6.5);
    auto p_audi = std::make_unique<PKW>("Audi",  100.0, 5.8);
    auto p_bmx  = std::make_unique<Fahrrad>("BMX", 25.0);

    // 3. 挂到路上：
    //    - BMW：一上来就开（Fahren）
    //    - Audi：t = 5s 之后才开（Parken）
    //    - BMX：t = 10s 之后才开（Parken）
    weg_auto.vAnnahme(std::move(p_bmw));              // 行驶 → 尾插
    weg_auto.vAnnahme(std::move(p_audi), 0.5);        // 停车 → 头插
    weg_auto.vAnnahme(std::move(p_bmx), 0.3);        // 停车 → 头插（在最前）

    // 4. 简单的模拟循环（假设你有某种“全局时间推进”）
    //    这里我示意：每 1 秒推进一次，跑到 t = 15
    std::cout << "\nSimulation Start\n";

    Weg::vKopf();

    for (int i = 0; i <= 15; ++i)
    {
        // 设置“当前仿真时间”：所有 Simulationsobjekt 的 p_dLokaleZeit
        // 这里按你实际全局时间管理的方式来，这里只示意：
        // z.B. 有一个 globale Funktion:
        // v_setze_zeit_fuer_alle_objekte(i);

        vSetZeit(i/10.0);
        weg_auto.vSimulieren();

        cout<<weg_auto<<endl;;
    }
}

void vAufgabe6()
{
	bInitialisiereGrafik(800,800);
    // 1. 创建两条路：一条有限速，一条不限速（名字和枚举按你自己的来）
    Weg weg_stadt("Stadtweg", 150.0, Tempolimit::Innerorts);      // 限速 50
    Weg weg_autobahn("Autobahn", 200.0, Tempolimit::Autobahn);   // 很大或无限
	int koordinaten[] = { 700, 300, 100, 300 }; // 两个点：(700,250) -> (100,250)
	bZeichneStrasse(weg_stadt.sgetName(), "BA", 600, 2, koordinaten);
	int koordinaten1[] = {10,10,700,700 };
	bZeichneStrasse(weg_autobahn.sgetName(), "DC", 900, 2, koordinaten1);
    // 2. 创建几辆车（这里举例 PKW 和 Fahrrad）

    unique_ptr<Fahrzeug> auto_schnell = make_unique<PKW>("Audi", 100.0, 6.0);   // 120 km/h，城市里会被限速 50
    unique_ptr<Fahrzeug> auto_langsam = make_unique<PKW>("VW",   120.0, 5.0);

    unique_ptr<Fahrzeug> bike_spaet  = make_unique<Fahrrad>("Bike_spaet", 55.0);
    unique_ptr<Fahrzeug> bike_frueh  = make_unique<Fahrrad>("Bike_frueh", 50.0);

    // 3. 把车放到路上
    //    没有 startzeit → 行驶中的车
    weg_stadt.vAnnahme(std::move(auto_schnell),1.2);          // PKW, Stadt, 应该触发限速
    weg_stadt.vAnnahme(std::move(auto_langsam));       // PKW, Autobahn, 可以用自己的最高速度

    //    有 startzeit → 停车的车（用 Parken 行为）
    weg_stadt.vAnnahme(std::move(bike_spaet), 0.5);       // t=3.0 起步
    weg_autobahn.vAnnahme(std::move(bike_frueh), 1.0);    // t=1.5 起步

    // 4. 仿真循环
    double dt = 0.04;   // 时间步长
    //Weg::vKopf();


    for (int i = 0; i < 500; ++i)  // 总共模拟 15 秒
    {
        //std::cout << "===== t = " << dGetZeit() << " s =====\n";
    	//std::cout<<weg_stadt<<endl<<weg_autobahn<<endl;
        // 先模拟 Stadtweg
        try {
            weg_stadt.vSimulieren();
        }
        catch (Fahrausnahme& e) {       // 一个 catch 接住 Losfahren + Streckenende
            e.vBearbeiten();            // 输出车名、路名、异常类型
        }
        // 再模拟 Autobahn
        try {
            weg_autobahn.vSimulieren();
        }
        catch (Fahrausnahme& e) {
            e.vBearbeiten();
        }
        // 全局时间往前走
        vSleep(10);
        vSetZeit(dGetZeit() + dt);   // 按你项目里的全局时间接口来写
        vSetzeZeit(dGetZeit() + dt);
    }
}

void test(){
	bInitialisiereGrafik(800,800);

    Weg weg_stadt("Stadtweg", 150.0, Tempolimit::Autobahn);      // 限速 50

    int koordinaten[] = { 700, 300, 100, 300 }; // 两个点：(700,250) -> (100,250)
    bZeichneStrasse(weg_stadt.sgetName(), "BA", 600, 2, koordinaten);

    unique_ptr<Fahrzeug> audi = make_unique<PKW>("Audi", 100.0, 6.0);   // 120 km/h，城市里会被限速 50
    weg_stadt.vAnnahme(std::move(audi));
    double dt = 0.04;   // 时间步长
        Weg::vKopf();

        for (int i = 0; i < 1500; ++i)  // 总共模拟 15 秒
        {
            //std::cout << "===== t = " << dGetZeit() << " s =====\n";
        	//std::cout<<weg_stadt<<endl<<weg_autobahn<<endl;
            // 先模拟 Stadtweg
            try {
                weg_stadt.vSimulieren();
            }
            catch (Fahrausnahme& e) {       // 一个 catch 接住 Losfahren + Streckenende
                e.vBearbeiten();            // 输出车名、路名、异常类型
            }
            // 全局时间往前走
            vSleep(10);
            vSetZeit(dGetZeit() + dt);   // 按你项目里的全局时间接口来写
            vSetzeZeit(dGetZeit() + dt);
        }

}

void test_grafik(){
	bInitialisiereGrafik(800,600);
	int koordinaten[] = { 700, 300, 100, 300 }; // 两个点：(700,250) -> (100,250)
	bZeichneStrasse("AB", "BA", 600, 2, koordinaten);
	int koordinaten1[] = { 250, 500, 250, 100 };
	bZeichneStrasse("CD", "DC", 400, 2, koordinaten1);
	bZeichnePKW("Audi", "AB", 0.5, 60.0, 27.5);
	bZeichneFahrrad("Bike", "BA", 0.8, 22.0);
	vSetzeZeit(100);
	vSleep(1000);
	bZeichnePKW("Audi", "AB", 0.4, 60.0, 27.5);
	bZeichneFahrrad("Bike", "BA", 0.5, 22.0);

	vSleep(5000);
	vSleep(5000);
	vSleep(5000);

	//vBeendeGrafik();
}
void vAufgabe6a()
{
    using vertagt::VListe;

    VListe<int> liste;

    // 1. 随机数生成器：固定 seed=0，整数 [1,10]
    static std::mt19937 device(0); //random number engine Mersenne Twister 19937 表示它的周期是 2^19937 -1
    //种子一致 生成的序列就完全一样
    std::uniform_int_distribution<int> dist(1, 10);
    //是随机数分布器
    //均匀分布的整数分布器

    // 生成一些随机数，比如 10 个
    for (int i = 0; i < 10; ++i)
    {
        int zufall = dist(device);
        liste.push_back(zufall);
    }

    std::cout << "Ausgangsliste:" << std::endl;
    v_print_vliste(liste);

    // 2. 在一个循环里对所有元素 >5 执行 erase()
    for (auto it = liste.begin(); it != liste.end(); ++it)
    {
        if (*it > 5)
        {
            liste.erase(it);
        }
    }

    std::cout << "Nach erase(>5), ohne vAktualisieren():" << std::endl;
    v_print_vliste(liste); // 按讲义，这里应该还没变

    // 3. 真正更新
    liste.vAktualisieren();

    std::cout << "Nach vAktualisieren():" << std::endl;
    v_print_vliste(liste); // 这里才看到 >5 的被删掉

    // 4. 头和尾再插入两个元素
    liste.push_front(42);
    liste.push_back(7);

    std::cout << "Nach push_front(42) und push_back(7):" << std::endl;
    v_print_vliste(liste);
}
int main() {
	//cout << "heart" << endl; // prints heart
	//vAufgabe4()
	//vAufgabe5();
	vAufgabe6();
	vAufgabe6a();
	//test();
	return 0;
}
