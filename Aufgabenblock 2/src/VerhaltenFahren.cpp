/*
 * VerhaltenFahren.cpp
 *
 *  Created on: 2025年11月13日
 *      Author: leonh
 */

#include "VerhaltenFahren.h"
#include "Fahrzeug.h"
#include "Weg.h"
#include "FahrausnahmeStreckenende.h"

using namespace std;

VerhaltenFahren::VerhaltenFahren(Weg& weg)
								:Verhalten(weg)
{
	// TODO 自动生成的构造函数存根

}

double VerhaltenFahren::dStrecke(Fahrzeug& fahrzeug, double dt){
	double AbschnittStrecke = fahrzeug.dGetAbschnittStrecke();
	double WegLaenge = p_cWeg.dGetLaenge();
	double ErlaubtGeschwindigkeit = fahrzeug.dGetGeschwindigkeit();
	double MoeglichStreck = ErlaubtGeschwindigkeit * dt;
    double Rest = WegLaenge - AbschnittStrecke;

	double RealStreck= min(MoeglichStreck, Rest);
	//cout << Rest << "," << RealStreck << endl;
	fahrzeug.vAddAbschnittStrecke(RealStreck);
	if (RealStreck < MoeglichStreck)
	{
		RealStreck = Rest;
		if (p_bout){
			p_bout = false;
			throw FahrausnahmeStreckenende(fahrzeug , p_cWeg);
		}
	}

	return RealStreck;
}

VerhaltenFahren::~VerhaltenFahren() {
	// TODO 自动生成的析构函数存根
}

