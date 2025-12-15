/*
 * Fahrrad2.h
 *
 *  Created on: 2025年10月27日
 *      Author: leonh
 */

#ifndef FAHRRAD_H_
#define FAHRRAD_H_

#include "Fahrzeug.h"

class Fahrrad : public Fahrzeug
{
private:
	const double p_dMinGeschwindigkeit = 12.0;
public:
	Fahrrad() = default;
	Fahrrad(const std::string Fahrzeugname, double MaxGeschwindigkeit);
	void vSimulieren() override;
	static void vKopf();
	void vAusgeben(std::ostream&) const override;
	double dGetGeschwindigkeit() const override;
	void vShow() override;
	virtual void vEinlesen(std::istream& is) override;
	virtual ~Fahrrad();
};
std::istream& operator>>(std::istream& is, Fahrrad& obj);

#endif /* FAHRRAD_H_ */
