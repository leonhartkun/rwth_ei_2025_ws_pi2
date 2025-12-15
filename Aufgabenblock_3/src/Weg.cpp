/*
 * Weg.cpp
 *
 *  Created on: 2025年11月10日
 *      Author: leonh
 */

#include "Weg.h"
#include "Tempolimit.h"
#include "Fahrzeug.h"
#include <iostream>
#include <string>
#include <iomanip>
#include "Fahrausnahme.h"
#include "vertagt_liste.h"
#include "Kreuzung.h"
#include <iterator>
#include <vector>
#include "SimuClient.h"

using namespace std;
namespace
{
    double tempolimit_zu_double(Tempolimit limit)
    {
        return static_cast<double>(limit);
    }
}

Weg::Weg(bool Ueberholverbot)
		: Simulationsobjekt(""),
		  p_dLaenge(0.0),
		  p_dTempolimit(tempolimit_zu_double(Tempolimit::Autobahn)),
		  p_bUeberholverbot(Ueberholverbot)
{}

Weg::Weg(const std::string& name,
         double laenge,
         Tempolimit limit,
         bool ueberholverbot)
    	 : Simulationsobjekt(name),
		 p_dLaenge(laenge),
         p_dTempolimit(tempolimit_zu_double(limit)),
         p_bUeberholverbot(ueberholverbot)
{
	cout<<"以新建路"<<p_sName
		<< "限速: " << p_dTempolimit <<endl;
}

Weg::Weg(const std::string& name,
         double laenge,
         double tempolimit,
         bool ueberholverbot)
    : Simulationsobjekt(name),
      p_dLaenge(laenge),
      p_dTempolimit(tempolimit),
      p_bUeberholverbot(ueberholverbot)
{cout<<"以新建路"<<p_sName
	 << "限速: "<<p_dTempolimit <<endl;}

void Weg::vSimulieren(){
	p_pFahrzeuge.vAktualisieren();
	for (auto & f : p_pFahrzeuge) {
	        if (f) {
	            try {
	            	//cout<<"载具: "<<f->sgetName()<<"开始模拟"<<endl;
	                f->vSimulieren();

	            }
	            catch (Fahrausnahme& ausnahme) {
	                ausnahme.vBearbeiten();
	            }
	        }
	    }
	p_pFahrzeuge.vAktualisieren();
}

void Weg::vAusgeben(std::ostream& out) const{
	Simulationsobjekt::vAusgeben(out);
	out << std::setw(10) << std::fixed
		<< std::setprecision(2) << p_dLaenge << "|"
		<< std::setw(10)<<dGetTempolimit() << "|(";

    // 输出车辆名列表
    bool first = true;
    for (const auto& fahrzeug : p_pFahrzeuge) {
        if (!first)
            out << ", ";  // 不是第一个则先输出逗号和空格
        out << fahrzeug->sgetName();
        first = false;
    }
    out << ")";
}

void Weg::vKopf(){
	cout << left << "|"
	     << setw(5)  << "ID"   << "|"
	     << setw(10) << "Name" << "|"
	     << setw(10) << "Laenge" << "|"
		 << setw(10) << "Maxges." << "|"
	     << setw(10) << "Fahrzeug"
		 << endl
	     << string(120, '-')
	     << endl;
}

double Weg::dGetTempolimit() const
{
    return p_dTempolimit;
}

double Weg::getTempolimit() const
{
    return dGetTempolimit();
}


double Weg::dGetLaenge() const{
	return p_dLaenge;
}

bool Weg::bGetUeberholverbot() const{
	return p_bUeberholverbot;
}


vertagt::VListe<std::unique_ptr<Fahrzeug>>& Weg::lGetFahrzeuge(){
		return p_pFahrzeuge;
}

int Weg::iGetFahrCount() const{
	return p_iFahrCount;
}

// Weg.cpp
void Weg::vAnnahme(std::unique_ptr<Fahrzeug> fahrzeug)
{
	//cout<<"路: "<<p_sName<<"接受行驶车辆"<<fahrzeug->sgetName()<<endl;
	fahrzeug->vSetSchleusentor(0.0);
    fahrzeug->vNeueStrecke(*this);                 // Fahren
    p_pFahrzeuge.push_back(std::move(fahrzeug));   // 行驶车 → 尾巴
    p_pFahrzeuge.back()->vSetPosition(0);
    for (auto& tmp : p_pFahrzeuge){
    	if (tmp->iGetPosition()<0){
    		continue;
    	}
    	tmp->vSetPosition(tmp->iGetPosition()+1);
    }
    p_iFahrCount += 1;
}

void Weg::vAnnahme(std::unique_ptr<Fahrzeug> fahrzeug, double start)
{
	fahrzeug->vSetSchleusentor(p_dLaenge);
    fahrzeug->vNeueStrecke(*this, start);          // Parken
    p_pFahrzeuge.push_front(std::move(fahrzeug));  // 停车车 → 头部
}

std::unique_ptr<Fahrzeug> Weg::pAbgabe(const Fahrzeug& fahrzeug)
{
    for (auto it = p_pFahrzeuge.begin(); it != p_pFahrzeuge.end(); ++it) {
        if (!*it) {
            continue; // 已经是空指针的话直接跳过
        }


        if (**it == fahrzeug) {
            //将所有权（unique_ptr 的占有权）从列表中分离出来
            std::unique_ptr<Fahrzeug> result = std::move(*it);
            //删除操作不要立刻执行，而是先登记为一个待执行的动作
            p_pFahrzeuge.erase(it);  // VListe::erase(it) → erzeugt VErase-Aktion
            //把对象的拥有权从函数内部移交给调用该函数的人（通过返回值 move 出去
            //p_iFahrCount -= 1;
            return result;
        }
    }

    return nullptr;
}

void Weg::vSetRueckWeg(const shared_ptr<Weg> &rueckweg){
	p_pRueckweg = rueckweg;
	//cout<<"路: "<<p_sName<<" 已设置回程路"<<p_pRueckweg.lock()->sgetName()<<endl;
}

shared_ptr<Weg> Weg::pHoleRueckweg() const {
        return p_pRueckweg.lock();
    }

void Weg::vSetZielKreuzung(const std::shared_ptr<Kreuzung> &kreuzung)
{
    p_pZielKreuzung = kreuzung;
}

std::shared_ptr<Kreuzung> Weg::pGetZielKreuzung() const
{
    return p_pZielKreuzung.lock();
}

void Weg::vSetStartKreuzung(const std::shared_ptr<Kreuzung> &kreuzung)
{
    p_pStartKreuzung = kreuzung;
    /*cout<<"路: "<<p_sName
		<<"链接路口: "<<p_pZielKreuzung.lock()->sgetName()
    	<<"(目标路口) , "<<kreuzung->sgetName()<<" (起始路口)"<<endl;*/
}

std::shared_ptr<Kreuzung> Weg::pGetStartKreuzung() const
{
    return p_pStartKreuzung.lock();
}

void Weg::vShow(int Koordinatenanzahl,const std::vector<int>& point_vector) const{
	std::vector<int> tmp = point_vector;

	bZeichneStrasse(p_sName,
					pHoleRueckweg()->sgetName(),
					p_dLaenge,
					Koordinatenanzahl,
					tmp.data());
}

Weg::~Weg() {
	// TODO 自动生成的析构函数存根
}


