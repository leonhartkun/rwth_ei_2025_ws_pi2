/*
 * FahrausnahmeStreckenende.cpp
 *
 *  Created on: 2025年11月18日
 *      Author: leonh
 */

#include "FahrausnahmeStreckenende.h"
#include "Fahrzeug.h"
#include "Weg.h"

using namespace std;

FahrausnahmeStreckenende::FahrausnahmeStreckenende(Fahrzeug& fahrzeug, Weg& weg)
												  : Fahrausnahme(fahrzeug, weg)
{
	// TODO 自动生成的构造函数存根

}

FahrausnahmeStreckenende::~FahrausnahmeStreckenende() {
	// TODO 自动生成的析构函数存根
}

void FahrausnahmeStreckenende::vBearbeiten(){
	// TODO 输出车辆到达终点异常
	   p_fFahrzeug.vZeichnen();
	   cout << "[Streckenende] "
	         << p_fFahrzeug.sgetName()
	         << " erreicht das Ende von Weg "
	         << p_wWeg.sgetName()
	         << "." << endl;
	   p_wWeg.pAbgabe(p_fFahrzeug);
}
