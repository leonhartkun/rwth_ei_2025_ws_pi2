/*
 * FahrausnahmeLosfahren.h
 *
 *  Created on: 2025年11月18日
 *      Author: leonh
 */

#ifndef FAHRAUSNAHMELOSFAHREN_H_
#define FAHRAUSNAHMELOSFAHREN_H_

#include "Fahrausnahme.h"

class FahrausnahmeLosfahren : public Fahrausnahme{
public:
	FahrausnahmeLosfahren(Fahrzeug& fahrzeug, Weg& weg);
	virtual ~FahrausnahmeLosfahren();

	void vBearbeiten() override;
};

#endif /* FAHRAUSNAHMELOSFAHREN_H_ */
