/*
 * Simulation.cpp
 *
 *  Created on: 2025年12月9日
 *      Author: leonh
 */
#include <fstream>
#include <memory>
#include <iostream>
#include <sstream>
#include <map>
#include <vector>
#include <string>
#include <stdexcept>
#include "Global.h"
#include "Simulation.h"
#include "Kreuzung.h"
#include "Weg.h"
#include "PKW.h"
#include "Fahrrad.h"
#include "Fahrausnahme.h"
#include "SimuClient.h"

using namespace std;

Simulation::Simulation() = default;

Simulation::~Simulation() = default;


void Simulation::vFuegeKreuzungEin(const std::string &name,
        						   const kreuzung_ptr &kreuzung_ptr)
{
	auto [it, neu] = KreuzungMap.insert({name, kreuzung_ptr});
	    if (!neu)
	    {
	        throw std::runtime_error("Kreuzung \"" + name + "\" existiert schon");
	    }
}

void Simulation::vEinlesen(std::istream &eingabe_strom,
		   	   	   	   	   bool mit_grafik)
{
	bool Graphic = true;
	string zeile;
	zeilen_nr = 0;

	Simulationsobjekt::vKopf();

	while (std::getline(eingabe_strom, zeile))
	    {
	        ++zeilen_nr;
	        std::istringstream zeilen_stream(zeile);

	        string schluesselwort;
	        zeilen_stream >> schluesselwort;
	        if (schluesselwort == "KREUZUNG")
	        {
	            auto kreuzungPtr = std::make_shared<Kreuzung>();

	            try
	            {

	            	zeilen_stream >> *kreuzungPtr;
	            }
	            catch (std::exception &e)
	            {
	                throw std::runtime_error("Zeile " + std::to_string(zeilen_nr) + ": Fehler beim Einlesen der Kreuzung: " + e.what());
	            }
	            //cout<<*kreuzungPtr<<endl;
	            std::string name = kreuzungPtr->sgetName();

	            vFuegeKreuzungEin(name, kreuzungPtr);
	        }
	        else if (schluesselwort == "STRASSE")
	        {
	            //cout << "准备构建Weg" << endl;
	        	auto HinWegPtr = std::make_shared<Weg>();
	        	auto RueckPtr = std::make_shared<Weg>();
	        	string sKreuzungStartName, sKreuzungZielName,sHinWegName,sRueckWegName;
	        	double dWegLaenge;
	        	int TempolimitNum,Koordinatenanzahl,GraphicX,GraphicY;
	        	bool bUberholverbot;
	        	Tempolimit tempolimit;
	        	std::vector<int> koordinaten;

	        	try{
	        		zeilen_stream >> sKreuzungStartName >> sKreuzungZielName >> sHinWegName >> sRueckWegName
								  >> dWegLaenge >> TempolimitNum >> bUberholverbot >> Koordinatenanzahl;
	        		//cout<<"Graphic place: ";
	        		//cout<<sHinWegName<<TempolimitNum<<endl;
	        		switch (TempolimitNum){
	        			        	case 1:
	        			        		tempolimit =Tempolimit::Innerorts;
	        			        		break;
	        			        	case 2:
	        			        		tempolimit = Tempolimit::Landstrasse;
	        			        		break;
	        			        	case 3:
	        			        		tempolimit = Tempolimit::Autobahn;
	        			        		break;
	        			        	}
	        		for (int i = 0; i < Koordinatenanzahl ; i++){
	        			zeilen_stream>>GraphicX>>GraphicY;
	        			//cout<<"<"<<GraphicX<<" , "<< GraphicY << ">, ";
	        			koordinaten.push_back(GraphicX);
	        			koordinaten.push_back(GraphicY);
	        		}
	        		//cout<<endl;
	        		p_HoleKreuzung(sKreuzungStartName)->vVerbinde(sHinWegName,
	        													  sRueckWegName,
																  dWegLaenge,
																  p_HoleKreuzung(sKreuzungStartName),
																  p_HoleKreuzung(sKreuzungZielName),
																  tempolimit,
																  tempolimit,
																  bUberholverbot,
																  Graphic,
																  Koordinatenanzahl,
																  koordinaten);
	        	}
	        	catch (std::exception &e){
	                throw std::runtime_error("Zeile " + std::to_string(zeilen_nr) + ": Fehler beim Einlesen der Kreuzung: " + e.what());
	            }

	        }

	        else if	(schluesselwort ==  "PKW"){
	        	//cout<<"准备构建PKW"<<endl;
	        	auto fahrzeug_ptr = std::make_unique<PKW>();
	        	try
	            {
	        		zeilen_stream >> *fahrzeug_ptr;
	            }
	        	catch (std::exception &e)
	        	{
	        		throw std::runtime_error("Zeile " + std::to_string(zeilen_nr) + ": Fehler beim Einlesen eines PKW: " + e.what());
	        	}
	        	//cout<<*fahrzeug_ptr<<endl;
	            std::string start_kreuzung_name;
	            double startzeit = 0.0;

	            if (!(zeilen_stream >> start_kreuzung_name >> startzeit))
	            {
	                throw std::runtime_error("Zeile " + std::to_string(zeilen_nr) + ": unvollstaendige PKW-Zeile (Startkreuzung/Zeit fehlt)");
	            }

	            auto start_kreuzung_ptr = p_HoleKreuzung(start_kreuzung_name);

	            //cout<<"车辆: "<<fahrzeug_ptr->sgetName() <<"于: "<<startzeit<<" s 开始运行"<<endl;

	            start_kreuzung_ptr->vAnnahme(std::move(fahrzeug_ptr), startzeit);
	        }
	        else if (schluesselwort == "FAHRRAD")
	        {
	            //cout << "准备构建Fahrrad" << endl;

	            auto fahrzeug_ptr = std::make_unique<Fahrrad>();
	            try
	            {
	                zeilen_stream >> *fahrzeug_ptr;
	            }
	            catch (std::exception &e)
	            {
	                throw std::runtime_error("Zeile " + std::to_string(zeilen_nr) + ": Fehler beim Einlesen eines Fahrrads: " + e.what());
	            }
	            //cout<<*fahrzeug_ptr<<endl;
	            std::string start_kreuzung_name;
	            double startzeit = 0.0;

	            if (!(zeilen_stream >> start_kreuzung_name >> startzeit))
	            {
	                throw std::runtime_error(
	                    "Zeile " + std::to_string(zeilen_nr) + ": unvollstaendige FAHRRAD-Zeile (Startkreuzung/Zeit fehlt)");
	            }

	            auto start_kreuzung_ptr = p_HoleKreuzung(start_kreuzung_name);

	            start_kreuzung_ptr->vAnnahme(std::move(fahrzeug_ptr), startzeit);
	        }
	    }
}


std::shared_ptr<Kreuzung> Simulation::p_HoleKreuzung(const std::string &name)
{
	auto it = KreuzungMap.find(name);
	if (it == KreuzungMap.end())
	{
        throw std::runtime_error("Zeil "+ std::to_string(zeilen_nr) +": Kreuzung \"" + name + "\" nicht gefunden");
	}
	return it->second;
}

void Simulation::vSimulieren(double dDauer, double dZeitschritt){
	if (dZeitschritt <= 0.0)
	    {
	        throw std::runtime_error("vSimulieren: zeitschritt muss > 0 sein");
	    }
	for(double zeit = 0; zeit < dDauer; zeit += dZeitschritt){
		vSetzeZeit(zeit);
		vSetZeit(zeit);
		for (auto &kv : KreuzungMap)
		        {
		            if (kv.second)
		            {
		                kv.second->vSimulieren();   // Kreuzung 里一般会把它的 Wege / Fahrzeuge 推进
		                //vSleep(10);
		            }
		        }
	}
}
