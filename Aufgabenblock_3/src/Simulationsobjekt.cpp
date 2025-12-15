/*
 * Simulationsobjekt.cpp
 *
 *  Created on: 2025年11月6日
 *      Author: leonh
 */

#include "Simulationsobjekt.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include "Global.h"

using namespace std;

int Simulationsobjekt::p_iNextID = 0;

Simulationsobjekt::Simulationsobjekt()
    : p_iID(++p_iNextID),   // 给 const p_iID 赋一个唯一 ID
      p_sName("")          // 名字先空，等 vEinlesen 来填
{
}

Simulationsobjekt::Simulationsobjekt(const std::string& Name)
									:p_iID(++p_iNextID),
									 p_sName(Name)
{
	// TODO 自动生成的构造函数存根
	//cout<<"create Simulationsobjekt: " << p_sName << ", ID = " << p_iID << endl;
}

void Simulationsobjekt::vAusgeben(std::ostream& os) const{
	os << "|"
	   << left  << setw(5)  << p_iID   << "|"
	   << left  << setw(10) << p_sName << "|";
}

Simulationsobjekt::~Simulationsobjekt() {
	// TODO 自动生成的析构函数存根
	//cout<<"delete Simulationsobjekt: " << p_sName << ", ID = " << p_iID <<endl;
}

void Simulationsobjekt::vKopf()
{
	//格式化输出表头
	cout << left << "|"
	     << setw(5)  << "ID"               << "|"
	     << setw(10) << "Name"             << "|"
	     << setw(20) << "MaxGeschw."       << "|"
	     << setw(15) << "Gesamtstrecke"    << "|"
	     << setw(20) << "Gesamtverbrauch"  << "|"
	     << setw(15) << "Tankinhalt"       << "|"
	     << setw(15) << "AktuellGeschw."   << "|"
		 << setw(15) << "TankstelleInhalt" << "|"
		 << endl
	     << string(120, '-')
		 << endl;
}

std::string Simulationsobjekt::sgetName(){
	return p_sName;
}

std::ostream& operator<<(std::ostream& o, const Simulationsobjekt& f)
{
    f.vAusgeben(o);
    return o;
}

void Simulationsobjekt::vEinlesen(std::istream& is)
{
    //如果已经有名字，禁止再次读入
    if (!p_sName.empty())
    {
        throw std::runtime_error("Simulationsobjekt bereits initialisiert");
    }

    //只读名字
    is >> p_sName;
    //cout<<p_sName<<endl;
}

std::istream& operator>>(std::istream& is, Simulationsobjekt& obj)
{
    obj.vEinlesen(is);
    return is;
}
