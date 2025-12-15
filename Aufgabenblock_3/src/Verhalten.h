/*
 * Verhalten.h
 *
 *  Created on: 2025年11月13日
 *      Author: leonh
 */

#ifndef VERHALTEN_H_
#define VERHALTEN_H_

class Weg;         // 前置声明
class Fahrzeug;    // 前置声明

class Verhalten {
protected:
    Weg& p_cWeg;

public:
	Verhalten(Weg& weg);
	virtual ~Verhalten()=default;

	virtual double dStrecke(Fahrzeug& a_fzg, double dt) = 0;
	Weg& wGetweg();
};

#endif /* VERHALTEN_H_ */
