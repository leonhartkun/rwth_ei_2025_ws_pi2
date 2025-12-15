/*
 * Verhalten.cpp
 *
 *  Created on: 2025年11月13日
 *      Author: leonh
 */

#include "Verhalten.h"
#include "Weg.h"

Verhalten::Verhalten(Weg& weg)
					:p_cWeg(weg)
{
	// TODO 自动生成的构造函数存根
}

Weg& Verhalten::wGetweg(){
	return p_cWeg;
}
