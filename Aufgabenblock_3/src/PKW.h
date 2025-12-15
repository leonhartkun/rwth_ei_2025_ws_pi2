/*
 * PKW2.h
 *
 *  Created on: 2025年10月27日
 *      Author: leonh
 */

#ifndef PKW_H_
#define PKW_H_

#include "Fahrzeug.h"
#include <limits>

class Kreuzung;

class PKW : public Fahrzeug {
private:
	double p_dVerbrauch;//油耗
	double p_dTankvolumen;//油箱容积
	double p_dTankinhalt;//当前油量
	double p_dGesamtVerbrauch = 0.0;//总油耗
public:
	PKW() = default;
	PKW(const std::string Fahrzeugname, double MaxGeschwindigkeit, double verbrauch, double tankvolumen = 55.0);
	static void vKopf();
	void vAusgeben(std::ostream&) const override;
	double dTanken(double dMenge = std::numeric_limits<double>::infinity()) override;
	void vSimulieren() override;
	double dGetGeschwindigkeit() const override;
	void vShow() override;
	virtual ~PKW();
    bool bBlockiertVerkehr() const override;
    virtual void vEinlesen(std::istream& is) override;
};
std::istream& operator>>(std::istream& is, PKW& obj);

#endif /* PKW_H_ */
