/*
 * VerhaltenParken.h
 *
 *  Created on: 2025年11月13日
 *      Author: leonh
 */

#ifndef VERHALTENPARKEN_H_
#define VERHALTENPARKEN_H_

#include "Verhalten.h"
#include "VerhaltenFahren.h"

class VerhaltenParken : public Verhalten
{
private:
	double p_dStartzeit;
	VerhaltenFahren p_cFahren;
	bool p_bStartzeitGemeldet = false;
public:
	VerhaltenParken(Weg& weg , double startzeit);
	virtual ~VerhaltenParken();

	double dStrecke(Fahrzeug& a_fzg, double dt) override;
};

#endif /* VERHALTENPARKEN_H_ */
