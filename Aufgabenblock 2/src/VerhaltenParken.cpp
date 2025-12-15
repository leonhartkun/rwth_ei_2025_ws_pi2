/*
 * VerhaltenParken.cpp
 *
 *  Created on: 2025年11月13日
 *      Author: leonh
 */

#include "VerhaltenParken.h"
#include "Verhalten.h"
#include "FahrausnahmeLosfahren.h"
#include <iostream>
#include "Global.h"

using namespace std;

VerhaltenParken::VerhaltenParken(Weg& weg , double startzeit)
								:Verhalten(weg),
								 p_dStartzeit(startzeit),
								 p_cFahren(weg)

 {
	// TODO 自动生成的构造函数存根

}

double VerhaltenParken::dStrecke(Fahrzeug& fahrzeug, double dt)
{
    double aktuelle_zeit = dGetZeit();   // ← 车辆当前仿真时间，这个必须有

    if (aktuelle_zeit < p_dStartzeit)
    {
        // 还没到 startzeit → 停车不动
        return 0.0;
    }
    if (!p_bStartzeitGemeldet)
    {
        p_bStartzeitGemeldet = true;
        //cout<<aktuelle_zeit<<endl;
        throw FahrausnahmeLosfahren(fahrzeug, p_cWeg);
    }
    return p_cFahren.dStrecke(fahrzeug, dt);
}


VerhaltenParken::~VerhaltenParken() {
	// TODO 自动生成的析构函数存根
}

