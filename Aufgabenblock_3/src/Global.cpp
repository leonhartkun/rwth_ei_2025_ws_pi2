/*
 * Global.cpp
 *
 *  Created on: 2025年11月20日
 *      Author: leonh
 */

#include <vector>
#include <algorithm>
#include "Global.h"
#include "Kreuzung.h"

static double p_dZeit = 0.0;   // 只在这个编译单元里可见

void vSetZeit(double zeit){
	p_dZeit = zeit;
}

double dGetZeit(){
	return p_dZeit;
}
