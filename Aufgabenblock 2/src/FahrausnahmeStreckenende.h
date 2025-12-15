/*
 * FahrausnahmeStreckenende.h
 *
 *  Created on: 2025年11月18日
 *      Author: leonh
 */

#ifndef FAHRAUSNAHMESTRECKENENDE_H_
#define FAHRAUSNAHMESTRECKENENDE_H_

#include "Fahrausnahme.h"

class FahrausnahmeStreckenende : public Fahrausnahme{
public:
	FahrausnahmeStreckenende(Fahrzeug& fahrzeug, Weg& weg);
	virtual ~FahrausnahmeStreckenende();

	void vBearbeiten() override;
};

#endif /* FAHRAUSNAHMESTRECKENENDE_H_ */
