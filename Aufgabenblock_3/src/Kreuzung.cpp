/*
 * Kreuzung.cpp
 *
 *  Created on: 2025年11月29日
 *      Author: leonh
 */
#include <list>
#include <memory>
#include <random>
#include <vector>
#include <stdexcept>
#include <iomanip>
#include "Kreuzung.h"
#include "Simulationsobjekt.h"
#include "Weg.h"
#include "Fahrzeug.h"
using namespace std;

Kreuzung::Kreuzung(const string& Name, double Tankstelle)
				  : Simulationsobjekt(Name),
					p_dTankstelle(Tankstelle)
{
	// TODO 自动生成的构造函数存根

}

void Kreuzung::vVerbinde(const string& HinWegName,
                         const string& RueckWegName,
                         double WegLaenge,
                         shared_ptr<Kreuzung> StartKreuzung,
                         shared_ptr<Kreuzung> ZielKreuzung,
                         Tempolimit limithin,
						 Tempolimit limitrueck,
                         bool Ueberholverbot)
{
    auto p_HinWeg = make_shared<Weg>(HinWegName,
                                     WegLaenge,
                                     limithin,
                                     Ueberholverbot);
    auto p_RueckWeg = make_shared<Weg>(RueckWegName,
                                       WegLaenge,
                                       limitrueck,
                                       Ueberholverbot);

    // 正反向 Weg 互相关联
    p_HinWeg->vSetRueckWeg(p_RueckWeg);
    p_RueckWeg->vSetRueckWeg(p_HinWeg);


    // 告诉每条 Weg：终点 Kreuzung 在哪
    p_HinWeg->vSetZielKreuzung(ZielKreuzung);  // Hin:  Start -> Ziel
    p_HinWeg->vSetStartKreuzung(StartKreuzung);
    p_RueckWeg->vSetZielKreuzung(StartKreuzung); // Rück: Ziel -> Start
    p_RueckWeg->vSetStartKreuzung(ZielKreuzung);


    cout<<StartKreuzung->sgetName()<<","<<
    		ZielKreuzung->sgetName()
			<<" enthalt weg:"
    		<<p_HinWeg->sgetName()<< ", "
    		<<p_RueckWeg->sgetName()<<endl;

    // 只把 HinWeg 注册到 StartKreuzung（你现在坚持的设计）
    StartKreuzung->p_pWeg.push_back(p_HinWeg);
    ZielKreuzung->p_pWeg.push_back(p_HinWeg);
    StartKreuzung->p_pWeg.push_back(p_RueckWeg);
    ZielKreuzung->p_pWeg.push_back(p_RueckWeg);
    // 如果将来你要让 Ziel 也能直接从这条 Straße 出发，再考虑把 RückWeg 也 push 进去

}

void Kreuzung::vVerbinde(const string& HinWegName,
                         const string& RueckWegName,
                         double WegLaenge,
                         shared_ptr<Kreuzung> StartKreuzung,
                         shared_ptr<Kreuzung> ZielKreuzung,
                         Tempolimit limithin,
						 Tempolimit limitrueck,
                         bool Ueberholverbot,
						 bool Graphic,
						 int  Koordinatenanzahl,
						 vector<int>  point_vector)
{
    auto p_HinWeg = make_shared<Weg>(HinWegName,
                                     WegLaenge,
                                     limithin,
                                     Ueberholverbot);
    auto p_RueckWeg = make_shared<Weg>(RueckWegName,
                                       WegLaenge,
                                       limitrueck,
                                       Ueberholverbot);

    // 正反向 Weg 互相关联
    p_HinWeg->vSetRueckWeg(p_RueckWeg);
    p_RueckWeg->vSetRueckWeg(p_HinWeg);


    // 告诉每条 Weg：终点 Kreuzung 在哪
    p_HinWeg->vSetZielKreuzung(ZielKreuzung);  // Hin:  Start -> Ziel
    p_HinWeg->vSetStartKreuzung(StartKreuzung);
    p_RueckWeg->vSetZielKreuzung(StartKreuzung); // Rück: Ziel -> Start
    p_RueckWeg->vSetStartKreuzung(ZielKreuzung);


    /*cout<<StartKreuzung->sgetName()<<","<<
    		ZielKreuzung->sgetName()
			<<" enthalt weg:"
    		<<p_HinWeg->sgetName()<< ", "
    		<<p_RueckWeg->sgetName()<<endl;*/

    // 只把 HinWeg 注册到 StartKreuzung（你现在坚持的设计）
    StartKreuzung->p_pWeg.push_back(p_HinWeg);
    ZielKreuzung->p_pWeg.push_back(p_HinWeg);
    StartKreuzung->p_pWeg.push_back(p_RueckWeg);
    ZielKreuzung->p_pWeg.push_back(p_RueckWeg);
    // 如果将来你要让 Ziel 也能直接从这条 Straße 出发，再考虑把 RückWeg 也 push 进去
    if (Graphic){
    	p_HinWeg->vShow(Koordinatenanzahl, point_vector);
    }
}


void Kreuzung::vTanken(Fahrzeug& fahrzeug){
	if (p_dTankstelle > 0){
		double TankenVolumen = fahrzeug.dTanken();
		p_dTankstelle -= TankenVolumen;
		if (p_dTankstelle < 0){
			p_dTankstelle = 0;
		}
	}
}

void Kreuzung::vAnnahme(std::unique_ptr<Fahrzeug> fahrzeug, double startzeit, bool ObTanken){
	if (ObTanken){
		vTanken(*fahrzeug);
	}
	if (p_pWeg.empty()) {
	    return;
	}

	auto erster_weg = p_pWeg.front();   // list<shared_ptr<Weg>> 的第一个元素

	erster_weg->vAnnahme(std::move(fahrzeug), startzeit);
}

void Kreuzung::vSimulieren()
{
    for (auto &weg : p_pWeg) {
        if (weg) {
        	//cout<<weg->sgetName()<<"开始模拟"<<endl;
            weg->vSimulieren();
        }
    }
}

shared_ptr<Weg> Kreuzung::pZufaelligerWeg(Weg& r_AkunftWeg)
{
	cout<<p_pWeg.size()<<endl;
    if (p_pWeg.empty())
    {
        return nullptr;   // 理论不该发生，有就说明建图错了
    }

    if (p_pWeg.size() == 2)
    {
    	cout<<"原路返回"<<endl;
        return r_AkunftWeg.pHoleRueckweg();
    }

    //禁止掉头
    shared_ptr<Weg> p_RueckWeg = r_AkunftWeg.pHoleRueckweg(); //返回路
	string sRueckWegName = p_RueckWeg->sgetName(); //返回路名 保留
	string sAnkunftWegZielKreuzung = r_AkunftWeg.pGetZielKreuzung()->sgetName();//当前路结束标
	vector<string> LegalWeg;
	cout<<"当前路: "<<r_AkunftWeg.sgetName()<<endl;
	p_pWeg.sort();
	p_pWeg.unique();
    for (auto i = p_pWeg.begin(); i != p_pWeg.end(); i++){
    	string Aktuellename = (*i)->sgetName();
    	string ZielKreuzungName = (*i)->pGetZielKreuzung()->sgetName();
    	string StartKreuzungName = (*i)->pGetStartKreuzung()->sgetName();
    	if (Aktuellename == r_AkunftWeg.sgetName()){
    		//cout<<Aktuellename<<"同名, skip"<<endl;
    	}
    	else if(Aktuellename == sRueckWegName){
    		//cout<<Aktuellename<<"反向路, skip"<<endl;
    	}
    	else if(ZielKreuzungName == sAnkunftWegZielKreuzung){
    		if (ZielKreuzungName == StartKreuzungName){
    			LegalWeg.push_back(Aktuellename);
    			//cout<<Aktuellename<<"环路,给机会收录"<<endl;
    		}
    		//cout<<Aktuellename<<"逆行路, skip"<<endl;
    	}
    	else{
    		LegalWeg.push_back(Aktuellename);
    		//cout<<Aktuellename<<"收录"<<endl;
    	}
    }
    static std::mt19937 g_Gerat(0);
    std::uniform_int_distribution<int> dist(0, LegalWeg.size()-1);
    int RandomNum = dist(g_Gerat);
    cout<<"随机路: "<<LegalWeg[RandomNum]<<endl;
    for (auto i = p_pWeg.begin(); i != p_pWeg.end(); i++){
    	if ((*i)->sgetName() == LegalWeg[RandomNum]){
    		return (*i);
    	}
    }
    return r_AkunftWeg.pHoleRueckweg();
}


double Kreuzung::dGetTankInhalt(){
	return p_dTankstelle;
}

void Kreuzung::vEinlesen(std::istream& is)
{
	//cout<<"读入Kreuzung: ";
    Simulationsobjekt::vEinlesen(is);

    is >> p_dTankstelle;

    if (p_dTankstelle < 0.0)
    {
        throw std::runtime_error("Tankstelle darf nicht negativ sein");
    }
}

void Kreuzung::vAusgeben(std::ostream& os) const{
	Simulationsobjekt::vAusgeben(os);
	os << setw(20) <<"         -"   << "|"     // 占位跳过油耗
       << setw(15) << "       -"    << "|"
	   << setw(20) << "       -"    << "|"
	   << setw(15) << "       -"    << "|"
	   << setw(15) << "       -"    << "|"
	   << setw(15) << p_dTankstelle << "|";  // 当前速度
}
Kreuzung::~Kreuzung() {
	// TODO 自动生成的析构函数存根
}

std::istream& operator>>(std::istream& is, Kreuzung& obj)
{
    obj.vEinlesen(is);
    return is;
}
