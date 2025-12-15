/*
 * Simulation.h
 *
 *  Created on: 2025年12月9日
 *      Author: leonh
 */

#ifndef SIMULATION_H_
#define SIMULATION_H_

#include <map>
#include <memory>
#include <string>
#include <iosfwd>

class Kreuzung;      // 前向声明
class Fahrausnahme;  // 前向声明

class Simulation {

private:
    using kreuzung_ptr = std::shared_ptr<Kreuzung>;

    std::map<std::string, kreuzung_ptr> KreuzungMap;

    int zeilen_nr = 0;
protected:
    bool bMitGrafik = false;
public:
	Simulation();
	virtual ~Simulation();

	void vSimulieren(double dauer,
			         double zeitschritt);
	void vEinlesen(std::istream &eingabe_strom,
				   bool mit_grafik = false);

	std::shared_ptr<Kreuzung> p_HoleKreuzung(const std::string &name);

    void vFuegeKreuzungEin(const std::string &name,
                           const kreuzung_ptr &kreuzung_ptr);


};

#endif /* SIMULATION_H_ */
