/*
 * Kreuzung.h
 *
 *  Created on: 2025年11月29日
 *      Author: leonh
 *
 */

#ifndef KREUZUNG_H_
#define KREUZUNG_H_

#include <list>
#include <memory>
#include <limits>
#include <vector>
#include "Simulationsobjekt.h"
#include "Weg.h"
#include "Fahrzeug.h"

class Weg;
class Fahrzeug;
using namespace std;

class Weg;         // 前置声明
class Fahrzeug;    // 前置声明

class Kreuzung : public Simulationsobjekt {
private:
	list<shared_ptr<Weg>> p_pWeg;
	double p_dTankstelle;
public:
	Kreuzung() = default;
	Kreuzung(const string& Name, double Tankstelle = 0.0);
	virtual ~Kreuzung();

	static void vVerbinde(const string& HinWegName,
						  const string& RueckWegName,
						  double WegLaenge,
						  shared_ptr<Kreuzung> StartKreuzung,
						  shared_ptr<Kreuzung> ZielKreuzung,
						  Tempolimit limithin,
						  Tempolimit limitrueck,
						  bool Ueberholverbot,
						  bool Graphic,
						  int Koordinatenanzahl,
						  vector<int> point_vector);
	static void vVerbinde(const string& HinWegName,
							  const string& RueckWegName,
							  double WegLaenge,
							  shared_ptr<Kreuzung> StartKreuzung,
							  shared_ptr<Kreuzung> ZielKreuzung,
							  Tempolimit limithin,
							  Tempolimit limitrueck,
							  bool Ueberholverbot);
	void vTanken(Fahrzeug& fahrzeug);
	void vAnnahme(std::unique_ptr<Fahrzeug> fahrzeug, double startzeit, bool ObTanken=true);
	void vSimulieren() override;
	void vAusgeben(std::ostream&) const override;
	double dGetTankInhalt();
	shared_ptr<Weg> pZufaelligerWeg(Weg& aktueller_weg);
	virtual void vEinlesen(std::istream& is) override;

};
std::istream& operator>>(std::istream& is, Kreuzung& obj);

#endif /* KREUZUNG_H_ */
