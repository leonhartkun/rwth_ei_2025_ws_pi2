/*
 * Fahrzeug2.cpp
 *
 *  Created on: 2025年10月21日
 *      Author: Jiakun Yu
 */

#include "Fahrzeug.h"
#include <iostream>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include "Verhalten.h"
#include "VerhaltenFahren.h"
#include "VerhaltenParken.h"
#include "Global.h"

using namespace std;

Fahrzeug::Fahrzeug()
				: Simulationsobjekt(""),
				  p_dMaxGeschwindigkeit(0.0),
				  p_dGesamtStrecke(0.0),
			  	  p_dGesamtZeit(0.0),
				  p_dZeit(0.0),
				  p_dGeschwindigkeit(0.0),
				  TmpStrecke(0.0),
				  p_pVerhalten(nullptr),
				  p_dAbschnittStrecke(0.0),
				  p_dSchleusentor(0.0)
{
	/* 构造无源生成函数，用于记录车辆名字(无源使用"")
	 * 以及使用p_iMaxID递增记录车辆id(p_iID)
	 * 未传入的数据全部置零
	 * 并进行信息的输出
	 */
	/*cout<<"create Fahrzeug: " << p_sName
		<< ", ID = " << p_iID << endl;*/
}

Fahrzeug::Fahrzeug(const string Fahrzeugname)
				: Simulationsobjekt(Fahrzeugname),
				  p_dMaxGeschwindigkeit(0.0),
				  p_dGesamtStrecke(0.0),
			  	  p_dGesamtZeit(0.0),
				  p_dZeit(0.0),
				  p_dGeschwindigkeit(0.0),
				  TmpStrecke(0.0),
				  p_pVerhalten(nullptr),
				  p_dAbschnittStrecke(0.0),
				  p_dSchleusentor(0.0)
{
	/* 构造有源生成函数，用于记录车辆名字(p_sFahrzeugname)
	 * 以及使用p_iMaxID递增记录车辆id(p_iID)
	 * 未传入的数据全部置零
	 * 并进行信息的输出
	 */
	/*cout<<"create Fahrzeug: " << p_sName
		<< ", ID = " << p_iID
		<< endl;*/
}

Fahrzeug::Fahrzeug(const string Fahrzeugname, const double MaxGeschwindigkeit)
				: Simulationsobjekt(Fahrzeugname),
				  p_dMaxGeschwindigkeit(MaxGeschwindigkeit > 0 ? MaxGeschwindigkeit : 0.0), // 重点
				  p_dGesamtStrecke(0.0),
				  p_dGesamtZeit(0.0),
				  p_dZeit(0.0),
				  p_dGeschwindigkeit(MaxGeschwindigkeit),
				  TmpStrecke(0.0),
				  p_pVerhalten(nullptr),
				  p_dAbschnittStrecke(0.0),
				  p_dSchleusentor(0.0)
{
	/* 构造有源生成函数，用于记录车辆名字(p_sFahrzeugname),车辆最大速度(p_dMaxGeschwindigkeit)
	* 以及使用p_iMaxID递增记录车辆id(p_iID)
	* 未传入的数据全部置零
    * 并进行信息的输出
    */
    if (MaxGeschwindigkeit <= 0) {
        std::cerr << "Warning! max_speed not available, the speed must bigger than 0! ("
                  << p_dMaxGeschwindigkeit << "). Setze auf 0." << std::endl;
    }
    /*cout<<"create Fahrzeug: " << p_sName
    	<< ", ID = " << p_iID
		<< ", vmax= " << p_dMaxGeschwindigkeit
		<<endl;*/
}

void Fahrzeug::vKopf()
{
	//格式化输出表头
	cout << left << "|"
	     << setw(5)  << "ID" << "|"
	     << setw(10) << "Name" << "|"
	     << setw(20) << "MaxGeschw." << "|"
	     << setw(15) << "Gesamtstrecke" << "|"
	     << setw(20) << "Gesamtverbrauch" << "|"
	     << setw(15) << "Tankinhalt" << "|"
	     << setw(15) << "AktuellGeschw." << "|"  // 最后一列
	     << endl
	     << string(120, '-')
		 << endl;
}

void Fahrzeug::vAusgeben(std::ostream& os) const
{
	Simulationsobjekt::vAusgeben(os);
    os << left  << setw(20) << fixed << setprecision(2) << p_dMaxGeschwindigkeit << "|"
       << left  << setw(15) << fixed << setprecision(2) << p_dGesamtStrecke << "|";
}

void Fahrzeug::vSimulieren()
{
    //通过计算时间差模拟各项数据
	if (p_dGeschwindigkeit <= 0.0)
	{
		p_dGeschwindigkeit = p_dMaxGeschwindigkeit;
	}
    dt = dGetZeit() - p_dZeit;// 计算与上次处理的时间差
    if (dt <= 0.0) return;// 防重复处理 / 非法回退保护：同一时刻或倒退都不更新
    TmpStrecke = p_pVerhalten->dStrecke(*this, dt);
    p_dGeschwindigkeit = TmpStrecke/dt;
    p_dGesamtStrecke += TmpStrecke;// 以给定速度行驶
    //p_pVerhalten->wGetweg().vSetVerbotLaenge(min(p_pVerhalten->wGetweg().dGetVerbotLaenge(),p_dAbschnittStrecke));
    //p_dAbschnittStrecke += TmpStrecke;
    p_dGesamtZeit += dt;// 累计总行驶时间
    p_dZeit = dGetZeit();// 更新“最后一次处理时间”为当前全局时刻
}

double Fahrzeug::dTanken(double) {
    // 基类默认“不加油”，返回 0。让 Fahrrad 之类不需要实现也能实例化。
	return 0;
}

void Fahrzeug::vNeueStrecke(Weg& weg){
	p_pVerhalten = std::make_unique<VerhaltenFahren>(weg);   //为这辆车在这条路上创建一个新的“行驶行为”
    p_dAbschnittStrecke = 0.0;                                //当前路段里程清零（在新路上从 0 开始）
}

void Fahrzeug::vNeueStrecke(Weg& weg, double startzeit)
{
    p_pVerhalten = std::make_unique<VerhaltenParken>(weg, startzeit);
    p_dAbschnittStrecke = 0.0;
}

void Fahrzeug::vSetSchleusentor(double Laenge){
	p_dSchleusentor = Laenge;
}

double Fahrzeug::dGetMaxGeschwindigkeit() const{
	return p_dMaxGeschwindigkeit;
}

double Fahrzeug::dGetAbschnittStrecke() const{
	return p_dAbschnittStrecke;
}

double Fahrzeug::dGetGeschwindigkeit() const{
	return p_dMaxGeschwindigkeit;
}

double Fahrzeug::dGetSchleusentor() const{
	return p_dSchleusentor;
}

int Fahrzeug::iGetPosition() const {
	return p_iPosition;
}

void Fahrzeug::vAddAbschnittStrecke(double laenge){
	p_dAbschnittStrecke += laenge;
	p_dSchleusentor = p_dAbschnittStrecke;
	//cout<<p_sName<<": 闸门: "<<p_dSchleusentor<<endl;
}

bool Fahrzeug::operator<(const Fahrzeug& rhs) const
{
    return this->p_dGesamtStrecke < rhs.p_dGesamtStrecke;
}

void Fahrzeug::vSetPosition(int position){
	p_iPosition = position;
}

Fahrzeug& Fahrzeug::operator=(const Fahrzeug& rhs)
{
    if (this == &rhs)
        return *this;  // 避免自赋值

    // 只复制“创建时就确定”的数据
    p_sName = rhs.p_sName;
    //p_dMaxGeschwindigkeit = rhs.p_dMaxGeschwindigkeit;

    // 其他变量不复制：ID 保持唯一、里程不动、行为对象不动

    return *this;
}

void Fahrzeug::vEinlesen(std::istream& is)
{
    // ✅ 先读 Simulationsobjekt 的部分（Name）
    Simulationsobjekt::vEinlesen(is);

    // ✅ 再读自己的部分（最大速度）
    is >> p_dMaxGeschwindigkeit;


    // ❌ 合法性检查
    if (p_dMaxGeschwindigkeit <= 0.0)
    {
        throw std::runtime_error("MaxGeschwindigkeit muss > 0 sein");
    }
}


std::istream& operator>>(std::istream& is, Fahrzeug& obj)
{
    obj.vEinlesen(is);
    return is;
}

Fahrzeug::~Fahrzeug() {
	/* 构造析构函数
	 * 输出删除/析构信息
	 */
	//cout<<"delete Fahrzeug: " << p_sName << ", ID = " << p_iID <<endl;

}


