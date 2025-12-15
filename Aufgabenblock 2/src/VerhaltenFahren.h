/*
 * VerhaltenFahren.h
 *
 *  Created on: 2025年11月13日
 *      Author: leonh
 */

#ifndef VERHALTENFAHREN_H_
#define VERHALTENFAHREN_H_

#include "Verhalten.h"

class VerhaltenFahren : public Verhalten{
private:
	bool p_bout = true;
public:
	VerhaltenFahren(Weg& weg);
	virtual ~VerhaltenFahren();

	double dStrecke(Fahrzeug& a_fzg, double dt) override;
};

#endif /* VERHALTENFAHREN_H_ */
