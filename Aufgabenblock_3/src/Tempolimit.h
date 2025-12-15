/*
 * Tempolimit.h
 *
 *  Created on: 2025年11月11日
 *      Author: leonh
 */

#ifndef TEMPOLIMIT_H_
#define TEMPOLIMIT_H_

#include <limits>

enum class Tempolimit {
	InnerortsNiedrig = 40,
    Innerorts   = 50,
	InnerortsMittel = 55,
	InnerortsHoch = 85,
    Landstrasse = 100,
	LandstrasseMittel = 115,
	LandstrasseHoch = 130,
    Autobahn    = std::numeric_limits<int>::max()
};

#endif /* TEMPOLIMIT_H_ */
