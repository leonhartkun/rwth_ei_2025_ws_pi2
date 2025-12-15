/*
 * Fahrausnahme.h
 *
 *  Created on: 2025年11月18日
 *      Author: leonh
 */

#ifndef FAHRAUSNAHME_H_
#define FAHRAUSNAHME_H_

#include <exception>
#include "Fahrzeug.h"
#include "Weg.h"
class Fahrausnahme : public std::exception
{
protected:
	Fahrzeug& p_fFahrzeug;
	Weg& p_wWeg;
public:
	Fahrausnahme(Fahrzeug& fahrzeug, Weg& weg);
	virtual ~Fahrausnahme();

	virtual void vBearbeiten() = 0;
};

#endif /* FAHRAUSNAHME_H_ */
