/*
 * PKW2.cpp
 *
 *  Created on: 2025年10月27日
 *      Author: leonh
 */

#include "PKW.h"
#include <iostream>
#include <iomanip>
#include "SimuClient.h"

using namespace std;

PKW::PKW(const std::string Fahrzeugname, double MaxGeschwindigkeit, double verbrauch, double tankvolumen)
		: Fahrzeug(Fahrzeugname , MaxGeschwindigkeit),
		  p_dVerbrauch(verbrauch),
		  p_dTankvolumen(tankvolumen),
		  p_dTankinhalt(tankvolumen/2)
{
	/*
	 * 通过父类构建PKW(小汽车)子类
	 * 传入数据: 载具名称 最大速度 油耗 油箱容积 当前油量
	 * 信息输出
	 */
	cout<<"create PKW: " << p_sName
		<< " ID = " << p_iID
		<< " verbrauch: " << p_dVerbrauch
		<< " ankvolumen: "<< p_dTankvolumen
		<< " tankinhalt: " << p_dTankinhalt
		<<endl;
}

void PKW::vAusgeben(std::ostream& o) const
{
	/*
	 * 格式化输出成员变量
	 */
	Fahrzeug::vAusgeben(o);
	o << left  << setw(20) << fixed << setprecision(2) << p_dGesamtVerbrauch << "|"
	  << left  << setw(15) << fixed << setprecision(2) << p_dTankinhalt << "|"
	  << left  << setw(15) << fixed << setprecision(2) << dGetGeschwindigkeit() << "|"
	  <<endl;
}

void PKW::vTanken(double dMenge)
{
	cout<<"Tanken: ";
	double difference = p_dTankvolumen - p_dTankinhalt;
	double add;
	if (dMenge >= difference)
	{
		add = difference;
		p_dTankinhalt = p_dTankvolumen;
	}
	else
	{
		p_dTankinhalt += dMenge;
		add = dMenge;
	}
	cout<< add << "L" <<endl;
}

void PKW::vSimulieren()
{
    /*
     *通过计算时间差模拟各项数据
     *小汽车子类需要增加油量判断
     */

	if (p_dTankinhalt > 0)
	{
		Fahrzeug::vSimulieren();
	}

	double tmp_Verbrauch = TmpStrecke * p_dVerbrauch / 100;
	p_dTankinhalt -= tmp_Verbrauch;
	p_dGesamtVerbrauch += tmp_Verbrauch;
	if (p_dTankinhalt < 0)
	{
		p_dTankinhalt = 0.0;
	}

	//cout << p_dAbschnittStrecke << "," << p_pVerhalten->wGetweg().dGetLaenge() <<endl;

	//bZeichnePKW(p_sName, p_pVerhalten->wGetweg().sgetName(), p_dAbschnittStrecke / p_pVerhalten->wGetweg().dGetLaenge() , dGetGeschwindigkeit(), p_dTankinhalt);

	vZeichnen();
}

void PKW::vZeichnen(){
	bZeichnePKW(p_sName, p_pVerhalten->wGetweg().sgetName(), p_dAbschnittStrecke / p_pVerhalten->wGetweg().dGetLaenge() , dGetGeschwindigkeit(), p_dTankinhalt);
}

double PKW::dGetGeschwindigkeit() const{
	Weg& weg = p_pVerhalten->wGetweg();
	double Geschwindigkeitlimit = weg.dGetTempolimit();
	double Geschwindigkeit = min(p_dMaxGeschwindigkeit, Geschwindigkeitlimit);

	return Geschwindigkeit;
}

PKW::~PKW() {
	// TODO 自动生成的析构函数存根
}

