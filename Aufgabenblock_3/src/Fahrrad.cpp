/*
 * Fahrrad2.cpp
 *
 *  Created on: 2025年10月27日
 *      Author: leonh
 */

#include "Fahrrad.h"
#include "Verhalten.h"
#include "Weg.h"
#include "SimuClient.h"
#include <iostream>
#include <iomanip>
#include <cmath>


using namespace std;

Fahrrad::Fahrrad(const std::string Fahrzeugname, double MaxGeschwindigkeit)
				: Fahrzeug(Fahrzeugname, MaxGeschwindigkeit)

{
	/*
	 * 通过父类构建Fahrrad(自行车)子类
	 * 传入数据: 载具名称 最大速度
	 * 信息输出
	 */
	/*
	cout<<"create Fahrrad: " << p_sName
		<< " ID = " << p_iID
		<< "Maxgeschwindigkeit: " << p_dMaxGeschwindigkeit
		<<endl;
		*/
}

double Fahrrad::dGetGeschwindigkeit() const{
	return p_dGeschwindigkeit;
}

void Fahrrad::vSimulieren(){
	Fahrzeug::vSimulieren();
	p_dGeschwindigkeit = p_dMaxGeschwindigkeit * pow(0.9,(((int)p_dAbschnittStrecke+19)/20));
	//cout<<p_sName<<((int)p_dAbschnittStrecke+19)/20<<endl;
	if (p_dGeschwindigkeit < p_dMinGeschwindigkeit)
	{
		p_dGeschwindigkeit = p_dMinGeschwindigkeit;
	}
	//bZeichneFahrrad(p_sName, p_pVerhalten->wGetweg().sgetName(), p_dAbschnittStrecke / p_pVerhalten->wGetweg().dGetLaenge() , dGetGeschwindigkeit());

	vShow();
}

void Fahrrad::vShow(){
	bZeichneFahrrad(p_sName, p_pVerhalten->wGetweg().sgetName(), p_dAbschnittStrecke / p_pVerhalten->wGetweg().dGetLaenge() , dGetGeschwindigkeit());
}

void Fahrrad::vAusgeben(std::ostream& os) const{
	Fahrzeug::vAusgeben(os);
	os << setw(20) <<"         -" << "|"     // 占位跳过油耗
       << setw(15) << "       -" << "|"     // 占位跳过油量
       << setw(15) << p_dGeschwindigkeit << "|"
	   << setw(15) << "       -" << "|" ;  // 当前速度
}


void Fahrrad::vEinlesen(std::istream& is)
{
	//cout<<"读入Fahrrad: ";
    Fahrzeug::vEinlesen(is);
}

Fahrrad::~Fahrrad() {
	// TODO 自动生成的析构函数存根
}

std::istream& operator>>(std::istream& is, Fahrrad& obj)
{
    obj.vEinlesen(is);
    return is;
}
