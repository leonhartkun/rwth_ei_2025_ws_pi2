/*
 * FahrausnahmeLosfahren.cpp
 *
 *  Created on: 2025年11月18日
 *      Author: leonh
 */

#include "FahrausnahmeLosfahren.h"
#include "Fahrzeug.h"
#include "Weg.h"

using namespace std;

FahrausnahmeLosfahren::FahrausnahmeLosfahren(Fahrzeug& fahrzeug, Weg& weg)
											: Fahrausnahme(fahrzeug , weg)
{
	// TODO 自动生成的构造函数存根

}

FahrausnahmeLosfahren::~FahrausnahmeLosfahren() {
	// TODO 自动生成的析构函数存根
}

void FahrausnahmeLosfahren::vBearbeiten(){
	// TODO 输出车辆开始起步异常

	p_wWeg.vAnnahme(std::move(p_wWeg.pAbgabe(p_fFahrzeug)));
	cout << "[Losfahren] "
	         << p_fFahrzeug.sgetName()
	         << " faehrt auf Weg "
	         << p_wWeg.sgetName()
	         << " los. Am Zeit: "
			 << dGetZeit()
			 << endl;
}
