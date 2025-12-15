//============================================================================
// Name        : Aufgabenblock_3.cpp
// Author      : Jiakun Yu
// Version     :
// Copyright   : RWTH IP2
// Description : Hello World in C++, Ansi-style
//============================================================================
#include <memory>
#include <iostream>
#include <iomanip>
#include <cmath>
#include <fstream>
#include "Weg.h"
#include "PKW.h"
#include "Fahrrad.h"
#include "Fahrausnahme.h"
#include "Fahrzeug.h"
#include "Global.h"
#include "SimuClient.h"
#include "Kreuzung.h"
#include "Simulation.h"

bool Graphic = true;

using namespace std;

struct t_StrassenLaenge
{
    double d_Laenge;
    int i_Knote;
};
template <int N>
t_StrassenLaenge t_BerechneStrassenLaenge(const int (&r_Strasse)[N])
{
    t_StrassenLaenge t_Ergebnis{};
    t_Ergebnis.d_Laenge = 0.0;
    t_Ergebnis.i_Knote = 0;

    for (int i = 0; i < N - 2; i += 2)
    {
        int x1 = r_Strasse[i];
        int y1 = r_Strasse[i + 1];
        int x2 = r_Strasse[i + 2];
        int y2 = r_Strasse[i + 3];

        double d_Dx = static_cast<double>(x2 - x1);
        double d_Dy = static_cast<double>(y2 - y1);

        t_Ergebnis.d_Laenge += std::sqrt(d_Dx * d_Dx + d_Dy * d_Dy);
        ++t_Ergebnis.i_Knote;
    }

    cout << t_Ergebnis.d_Laenge << "," << ++t_Ergebnis.i_Knote << endl;
    return t_Ergebnis;
}


void vAufgabe6()
{
	bInitialisiereGrafik(800,800);

    Weg weg_stadt("Stadtweg", 500.0, Tempolimit::Autobahn);
	int koordinaten[] = { 700, 300, 100, 300 };
	bZeichneStrasse(weg_stadt.sgetName(), "BA", 1500, 2, koordinaten);

    unique_ptr<Fahrzeug> auto_schnell = make_unique<PKW>("Audi", 120.0, 6.0);
    unique_ptr<Fahrzeug> auto_langsam = make_unique<PKW>("VW",   100.0, 5.0,10);

    unique_ptr<Fahrzeug> bike_spaet  = make_unique<Fahrrad>("Bike_spaet", 55.0);
    unique_ptr<Fahrzeug> bike_frueh  = make_unique<Fahrrad>("Bike_frueh", 20.0);

    weg_stadt.vAnnahme(std::move(auto_schnell),1);
    weg_stadt.vAnnahme(std::move(auto_langsam));

    weg_stadt.vAnnahme(std::move(bike_spaet), 0.4);
    weg_stadt.vAnnahme(std::move(bike_frueh), 0.1);


    double dt = 0.4;
    //Weg::vKopf();


    for (int i = 0; i < 100; ++i)
    {
        //std::cout << "===== t = " << dGetZeit() << " s =====\n";
    	//std::cout<<weg_stadt<<endl;
        // 先模拟 Stadtweg
        try {
            weg_stadt.vSimulieren();
        }
        catch (Fahrausnahme& e) {
            e.vBearbeiten();
        }

        vSleep(10);
        vSetZeit(dGetZeit() + dt);
        vSetzeZeit(dGetZeit() + dt);
    }
}

void vAufgabe7()
{
    // 开图
    bInitialisiereGrafik(1000, 1000);

    //====== 1. 创建 Kreuzung（带油量） ======
    auto k1 = make_shared<Kreuzung>("K1", 2000.0);
    auto k2 = make_shared<Kreuzung>("K2", 1500.0);
    auto k3 = make_shared<Kreuzung>("K3", 1000.0);
    auto k4 = make_shared<Kreuzung>("K4", 0.0);

    //====== 2. 在图上画 Kreuzung（坐标你可以随便调好看一点） ======
    bZeichneKreuzung(680, 40);   // K1
    bZeichneKreuzung(680, 300);   // K2
    bZeichneKreuzung(680, 570);   // K3
    bZeichneKreuzung(320, 300);   // K4

    //====== 3. 画 Straße + 建立 Weg（vVerbinde） ======
    t_StrassenLaenge t_Erg;

    int Strasse1[] = {680, 40, 680, 300};
    t_Erg = t_BerechneStrassenLaenge(Strasse1);
    bZeichneStrasse("W12", "W21", t_Erg.d_Laenge, t_Erg.i_Knote, Strasse1);
    Kreuzung::vVerbinde("W12", "W21", t_Erg.d_Laenge, k1, k2, Tempolimit::Autobahn, Tempolimit::Autobahn, false);

    int Strasse2[] = {680, 300, 850, 300, 970, 390, 970, 500, 850, 570, 680, 570};
    t_Erg = t_BerechneStrassenLaenge(Strasse2);
    bZeichneStrasse("W23a", "W32a", t_Erg.d_Laenge, t_Erg.i_Knote, Strasse2);
    Kreuzung::vVerbinde("W23a", "W32a", t_Erg.d_Laenge, k2, k3, Tempolimit::Autobahn,Tempolimit::Autobahn, false);

    int Strasse3[] = {680, 300, 680, 570};
    t_Erg = t_BerechneStrassenLaenge(Strasse3);
    bZeichneStrasse("W23b", "W32b", t_Erg.d_Laenge, t_Erg.i_Knote, Strasse3);
    Kreuzung::vVerbinde("W23b", "W32b", t_Erg.d_Laenge, k2, k3, Tempolimit::Autobahn,Tempolimit::Autobahn, false);

    int Strasse4[] = {680, 300, 320, 300};
    t_Erg = t_BerechneStrassenLaenge(Strasse4);
    bZeichneStrasse("W24", "W42", t_Erg.d_Laenge, t_Erg.i_Knote, Strasse4);
    Kreuzung::vVerbinde("W24", "W42", t_Erg.d_Laenge, k2, k4, Tempolimit::Autobahn,Tempolimit::Autobahn, false);

    int Strasse5[] = {680, 570, 500, 570, 350, 510, 320, 420, 320, 300};
    t_Erg = t_BerechneStrassenLaenge(Strasse5);
    bZeichneStrasse("W34", "W43", t_Erg.d_Laenge, t_Erg.i_Knote, Strasse5);
    Kreuzung::vVerbinde("W34", "W43", t_Erg.d_Laenge, k3, k4, Tempolimit::Autobahn,Tempolimit::Autobahn, false);

    int Strasse6[] = {320, 300, 320, 150, 200, 60, 80, 90, 70, 250, 170, 300, 320, 300};
    t_Erg = t_BerechneStrassenLaenge(Strasse6);
    bZeichneStrasse("W44a", "W44b", t_Erg.d_Laenge, t_Erg.i_Knote, Strasse6);
    Kreuzung::vVerbinde("W44a", "W44b", t_Erg.d_Laenge, k4, k4, Tempolimit::Autobahn, Tempolimit::Autobahn, false);

    //====== 4. 造几辆车，放到不同 Kreuzung 上 ======
    // 注意：vAnnahme 会自动把车丢到该 Kreuzung 的第一个 Weg 上
    std::unique_ptr<Fahrzeug> auto_1 = std::make_unique<PKW>("A1", 120.0, 6.0,999);
    std::unique_ptr<Fahrzeug> auto_2 = std::make_unique<PKW>("A2", 190.0, 5.5,999);
    std::unique_ptr<Fahrzeug> bike_1 = std::make_unique<PKW>("B1", 210.0, 0.1, 999);
    std::unique_ptr<Fahrzeug> bike_2 = std::make_unique<PKW>("B2", 200.0,  0.1, 999);

    // 起始时间随便给一点差异，方便观察
    k1->vAnnahme(std::move(auto_1), 0.0, true);   // 进站先加油
    k1->vAnnahme(std::move(auto_2), 1.5, true);
    k1->vAnnahme(std::move(bike_1), 0.5, false);  // 自行车不加油无所谓
    k1->vAnnahme(std::move(bike_2), 2.0, false);

    //====== 5. 时间循环：调用所有 Kreuzung::vSimulieren() ======
    double dt = 0.3;

    for (int i = 0; i < 400; ++i)
    {
        try {
            k1->vSimulieren();
        } catch (Fahrausnahme& e) {
            e.vBearbeiten();
        }

        try {
            k2->vSimulieren();
        } catch (Fahrausnahme& e) {
            e.vBearbeiten();
        }

        try {
            k3->vSimulieren();
        } catch (Fahrausnahme& e) {
            e.vBearbeiten();
        }

        try {
            k4->vSimulieren();
        } catch (Fahrausnahme& e) {
            e.vBearbeiten();
        }

        vSleep(20);                    // GUI 慢一点
        vSetZeit(dGetZeit() + dt);     // 逻辑时间
        vSetzeZeit(dGetZeit());        // 同步到图形
    }

    // 结束图形（可要可不要）
    // vBeendeGrafik();
}

void vAufgabe8()
{
    using std::cout;
    using std::cerr;
    using std::endl;

    std::ifstream eingabe_datei;

    // 让 ifstream 在 fail/bad 时直接抛异常
    eingabe_datei.exceptions(std::ifstream::failbit | std::ifstream::badbit);

    try
    {
        // 1. 打开 VO.dat
        eingabe_datei.open("VO.dat");

        // 2. 创建三个空对象（此时名字应该是空字符串）
        PKW pkw;
        Fahrrad fahrrad;
        Kreuzung kreuzung;

        // 3. 从文件中依次读入 PKW、Fahrrad、Kreuzung
        eingabe_datei >> pkw;
        eingabe_datei >> fahrrad;
        eingabe_datei >> kreuzung;

        // 4. 输出读入结果（依赖你已经实现好的 operator<<）
        cout << "------ eingelesene Objekte aus VO.dat ------" << endl;
        Simulationsobjekt::vKopf();
        cout << pkw << endl;
        cout << fahrrad << endl;
        cout << kreuzung << endl;
        cout << "--------------------------------------------" << endl;
    }
    catch (const std::exception& fehler)
    {
        // 5. 任何 std::exception（包括 ios_base::failure 和 runtime_error）都在这里处理
        cerr << "Fehler in vAufgabe8 beim Einlesen/Ausgeben: "
             << fehler.what() << std::endl;

        // 按题目要求：错误后立刻结束程序
        std::exit(EXIT_FAILURE);
    }
}

void vAufgabe9(){
	if (Graphic){
		bInitialisiereGrafik(1000,1000);
	}
	Simulation a;
	ifstream datei_stream("SimuDisplay.dat");
	a.vEinlesen(datei_stream,Graphic);
	a.vSimulieren(500, 0.1);
}
int main() {
    //vAufgabe6();
	//vAufgabe7();
	//vAufgabe8();
	//Fahrzeug::vKopf();
	vAufgabe9();
    return 0;
}
