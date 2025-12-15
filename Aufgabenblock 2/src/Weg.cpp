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

using namespace std;

Weg::Weg()
: Simulationsobjekt(""), p_dLaenge(0.0), p_eTempolimit(Tempolimit::Autobahn)
{}

Weg::Weg(const std::string& name, double laenge, Tempolimit limit)
: Simulationsobjekt(name), p_dLaenge(laenge), p_eTempolimit(limit)
{}

void Weg::vSimulieren(){
	p_pFahrzeuge.vAktualisieren();
	for (auto & f : p_pFahrzeuge) {
	        if (f) {
	            try {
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
	return static_cast<double>(p_eTempolimit);
}

double Weg::getTempolimit() const {
	return Weg::dGetTempolimit();
}

double Weg::dGetLaenge() const{
	return p_dLaenge;
}

// Weg.cpp
void Weg::vAnnahme(std::unique_ptr<Fahrzeug> fahrzeug)
{
	cout<<"尾部插入" << fahrzeug->sgetName() << endl;
    fahrzeug->vNeueStrecke(*this);                 // Fahren
    p_pFahrzeuge.push_back(std::move(fahrzeug));   // 行驶车 → 尾巴

}

void Weg::vAnnahme(std::unique_ptr<Fahrzeug> fahrzeug, double start)
{
	cout<<"头部插入"<<fahrzeug->sgetName()<<endl;
    fahrzeug->vNeueStrecke(*this, start);          // Parken
    p_pFahrzeuge.push_front(std::move(fahrzeug));  // 停车车 → 头部
}

// Fahrzeug aus Weg "abgeben"
std::unique_ptr<Fahrzeug> Weg::pAbgabe(const Fahrzeug& fahrzeug)
{
    for (auto it = p_pFahrzeuge.begin(); it != p_pFahrzeuge.end(); ++it) {
        if (!*it) {
            continue; // 已经是空指针的话直接跳过
        }

        // Vergleich über operator== (wie im Aufgabenblatt gefordert)
        if (**it == fahrzeug) {
            // 1. Besitz aus der Liste herauslösen
            std::unique_ptr<Fahrzeug> result = std::move(*it);

            // 2. Löschen NICHT sofort, sondern als Aktion vormerken
            p_pFahrzeuge.erase(it);  // VListe::erase(it) → erzeugt VErase-Aktion

            // 3. unique_ptr Besitz an Aufrufer zurückgeben
            return result;
        }
    }

    // Nichts gefunden → nullptr
    return nullptr;
}
Weg::~Weg() {
	// TODO 自动生成的析构函数存根
}

