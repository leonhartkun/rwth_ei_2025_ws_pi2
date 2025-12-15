/*
 * Simulationsobjekt.cpp
 *
 *  Created on: 2025年11月6日
 *      Author: leonh
 */

#include "Simulationsobjekt.h"
#include <iostream>
#include <iomanip>
#include "Global.h"

using namespace std;

int Simulationsobjekt::p_iNextID = 0;

Simulationsobjekt::Simulationsobjekt(const std::string& Name)
									:p_iID(++p_iNextID),
									 p_sName(Name)
{
	// TODO 自动生成的构造函数存根
	cout<<"create Simulationsobjekt: " << p_sName << ", ID = " << p_iID << endl;
}

void Simulationsobjekt::vAusgeben(std::ostream& os) const{
	os << "|"
	   << left  << setw(5)  << p_iID   << "|"
	   << left  << setw(10) << p_sName << "|";
}

Simulationsobjekt::~Simulationsobjekt() {
	// TODO 自动生成的析构函数存根
	cout<<"delete Simulationsobjekt: " << p_sName << ", ID = " << p_iID <<endl;
}

std::string Simulationsobjekt::sgetName(){
	return p_sName;
}

std::ostream& operator<<(std::ostream& o, const Simulationsobjekt& f)
{
    f.vAusgeben(o);
    return o;
}
